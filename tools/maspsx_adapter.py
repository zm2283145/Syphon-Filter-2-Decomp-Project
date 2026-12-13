"""Generic maspsx adapter: declared extern sizes inform GP decisions.

The pinned checkout is imported unchanged. This adds symbol metadata before
its normal processing. Only the opt-in --pic-local-jumps flag rewrites text:
position-independent DLF.RFF modules (OBJ_*.BNR) encode unconditional local
jumps as PC-relative BGEZ $0 branches, so `j $Lnn` becomes `bgez $0,$Lnn`.
The opt-in --pic-local-calls=NAME[,NAME...] flag likewise turns `jal NAME`
into the PC-relative `bal NAME` for calls to routines inside the same module.
The opt-in --module-base-symbols=NAME[,NAME...] flag models how those modules
reach their own data and take their own routines' addresses: the module base is
held in the reserved register $s7 ($23; no BNR routine ever writes it) and every
absolute HI16/LO16 pair against a module symbol becomes base-relative. The
two-word ASPSX expansions keep their size: `lw r,SYM` -> `nop; lw r,%gp_rel(SYM)($23)`,
`lw r,SYM($b)` -> `addu $at,$23,$b; lw r,%gp_rel(SYM)($at); nop` and `la r,SYM` ->
`move r,$23; addiu r,r,%gp_rel(SYM)`. The row links `_gp` at the nominal module
base, so %gp_rel(SYM) is the module offset (ld checks the signed 16-bit range).
"""
from pathlib import Path
import re,runpy,subprocess,sys
ROOT=Path(__file__).resolve().parents[1]
TOOL=ROOT/'local/toolchain/maspsx'
sys.path.insert(0,str(TOOL))
import maspsx

GAS_INDEXED_LOADS=False
PIC_LOCAL_JUMPS=False
PIC_LOCAL_CALLS=()
ABSOLUTE_EXTERNS=()
MFHI_LOAD_HAZARD=False
MODULE_BASE_SYMBOLS=()
MODULE_BASE_REGISTER='$23'

def module_base_rewrite(line,res):
    """Rewrite maspsx's output for one gcc line that references a module symbol."""
    text=maspsx.strip_comments(line).strip()
    pieces=text.split(None,1)
    op=pieces[0] if pieces else ''
    operand_re=r'(?:'+'|'.join(map(re.escape,MODULE_BASE_SYMBOLS))+r')(?:\+[0-9]+)?'
    base=MODULE_BASE_REGISTER
    if op=='la':
        m=re.fullmatch(r'(\$\w+),('+operand_re+r')',pieces[1])
        if not m or [maspsx.strip_comments(r).strip() for r in res].count(text)!=1:
            raise ValueError('Unsupported module-base address form: '+text)
        out=[]
        for r in res:
            if maspsx.strip_comments(r).strip()==text:
                out+=[f'addu\t{m[1]},{base},$0  # adapter: module base',
                      f'addiu\t{m[1]},{m[1]},%gp_rel({m[2]})']
            else: out.append(r)
        return out
    if op in maspsx.load_mnemonics or op in maspsx.store_mnemonics:
        m=re.fullmatch(r'(\$\w+),('+operand_re+r')(?:\((\$\w+)\))?',pieces[1])
        if not m:
            raise ValueError('Unsupported module-base access form: '+text)
        dest,operand,index=m[1],m[2],m[3]
        stripped=[maspsx.strip_comments(r).strip() for r in res]
        if index is None:
            if stripped.count(text)!=1:
                raise ValueError('Unexpected maspsx output for: '+text)
            out=[]
            for r,t in zip(res,stripped):
                if t==text:
                    out+=['nop  # adapter: module base (HI16 slot)',
                          f'{op}\t{dest},%gp_rel({operand})({base})']
                else: out.append(r)
            return out
        if op in maspsx.store_mnemonics and stripped.count(text)==1:
            # maspsx passes indexed stores through unexpanded; give them the load path's form.
            out=[]
            for r,t in zip(res,stripped):
                if t==text:
                    out+=['.set\tnoat',
                          f'addu\t$at,{base},{index}  # adapter: module base',
                          f'{op}\t{dest},%gp_rel({operand})($at)',
                          'nop  # adapter: module base (HI16 slot)',
                          '.set\tat']
                else: out.append(r)
            return out
        lui=f'lui\t$at,%hi({operand})'; addu=f'addu\t$at,$at,{index}'
        access=f'{op}\t{dest},%lo({operand})($at)'
        if stripped.count(lui)!=1 or stripped.count(addu)!=1 or stripped.count(access)!=1:
            raise ValueError('Unexpected maspsx expansion for: '+text)
        out=[]
        for r,t in zip(res,stripped):
            if t==lui: continue
            if t==addu: out.append(f'addu\t$at,{base},{index}  # adapter: module base')
            elif t==access:
                out.append(f'{op}\t{dest},%gp_rel({operand})($at)')
                # maspsx may already have inserted the load delay for a dependent
                # instruction. Reuse that slot only when no label intervenes.
                following = [x for x in stripped[stripped.index(access)+1:] if x and x != '.set\tat']
                if op not in maspsx.load_mnemonics or following != ['nop']:
                    out.append('nop  # adapter: module base (HI16 slot)')
            else: out.append(r)
        return out
    raise ValueError('Unsupported module-base symbol use: '+text)

def gas_indexed_load(line,res):
    """Delegate symbolic indexed integer loads to GNU as, keeping load delays.

    For lw $2,TABLE($3) the assembler uses $2 as the temporary, and for
    lw $2,TABLE($2) it uses $at to preserve the source index. The default
    maspsx expansion uses $at in both cases.
    """
    text=maspsx.strip_comments(line).strip()
    m=re.fullmatch(r'(lb|lbu|lh|lhu|lw)\s+(\$\d+),([A-Za-z_.$][\w.$]*(?:\+-?\d+)?)\((\$\d+)\)',text)
    if not m:
        return res
    op,dest,symbol,index=m.groups()
    expansion=['# EXPAND_AT START','.set\tnoat',f'lui\t$at,%hi({symbol})',
               f'addu\t$at,$at,{index}',f'{op}\t{dest},%lo({symbol})($at)',
               '.set\tat','# EXPAND_AT END']
    if res[:len(expansion)] != expansion:
        raise ValueError('Unexpected indexed load expansion: '+text)
    return [line]+res[len(expansion):]


class ExternAwareProcessor(maspsx.MaspsxProcessor):
    def process_line(self, line):
        res=super().process_line(line)
        if GAS_INDEXED_LOADS:
            res=gas_indexed_load(line,res)
        if MODULE_BASE_SYMBOLS:
            text=maspsx.strip_comments(line).strip()
            if (text and not text.startswith('.') and not text.endswith(':') and re.search(
                    r'(?<![A-Za-z_0-9.$])(?:'+'|'.join(map(re.escape,MODULE_BASE_SYMBOLS))
                    +r')(?![A-Za-z_0-9.$])',text)):
                res=module_base_rewrite(line,res)
        if not MFHI_LOAD_HAZARD:
            return res
        text=maspsx.strip_comments(line).strip()
        op=text.split('\t')[0] if text else ''
        if not op or op.startswith('.') or op.endswith(':'):
            return res
        previous=getattr(self,'_adapter_previous_op','')
        self._adapter_previous_op=op
        # ASPSX keeps two instructions between mflo/mfhi and the next mult/div
        # even when the one instruction in between is a register-based load;
        # pinned maspsx leaves that case to its load handling and emits no nop.
        if (previous in ('mflo','mfhi') and op in maspsx.load_mnemonics
                and re.search(r'\t\$\w+,-?\d*\(\$\w+\)$',text) and res
                and any(maspsx.strip_comments(r).strip()==text for r in res)
                and not any(maspsx.strip_comments(r).strip()=='nop' for r in res)):
            after=self.get_next_instruction(skip=0,ignore_nop=True,ignore_set=True)
            if any(after.startswith(x) for x in ('mult\t','multu\t','div\t','divu\t')):
                res=res+['nop  # adapter: mflo/mfhi, load, mult/div hazard']
        return res

    def preprocess_lines(self):
        if ABSOLUTE_EXTERNS:
            # Symbols that the original module reached with absolute (lui)
            # addressing although the compiler saw a small extern: drop their
            # size directive so neither GP selection nor GNU as treats them as small.
            self.lines=[line for line in self.lines if not re.fullmatch(
                r'\s*\.extern\s+('+'|'.join(map(re.escape,ABSOLUTE_EXTERNS))+r')\s*,.*',
                line.split('#',1)[0].rstrip())]
        if PIC_LOCAL_JUMPS:
            self.lines=[re.sub(r'^(\s*)j(\s+)(\$L[0-9]+)\s*$',r'\1bgez\2$0,\3',line)
                        for line in self.lines]
        if PIC_LOCAL_CALLS:
            names='|'.join(re.escape(name) for name in PIC_LOCAL_CALLS)
            self.lines=[re.sub(r'^(\s*)jal(\s+)('+names+r')\s*$',r'\1bal\2\3',line)
                        for line in self.lines]
        super().preprocess_lines()
        # The CLI otherwise appends a trailing-G0 for GNU as. Do not enable
        # extern GP selection when the effective backend threshold is zero.
        if '--dont-force-G0' not in sys.argv or not self.gp_allow:
            return
        externs={}
        for line in self.lines:
            text=line.split('#',1)[0].strip()
            match=re.fullmatch(r'\.extern\s+([A-Za-z_.$][A-Za-z_0-9.$]*)\s*,\s*(0[xX][0-9a-fA-F]+|[0-9]+)\s*',text)
            if not match:
                if text.startswith('.extern') and ',' in text:
                    raise ValueError('Unsupported extern-size expression: '+text)
                continue
            symbol=match[1]
            size=int(match[2],16 if match[2].lower().startswith('0x') else 10)
            if symbol in externs and externs[symbol]!=size:
                raise ValueError('Conflicting extern sizes: '+symbol)
            externs[symbol]=size
        for symbol,size in externs.items():
            if 0<size<=self.sdata_limit and self.gp_allow:
                for definitions in [self.sdata_entries,self.sbss_entries]:
                    if symbol in definitions and definitions[symbol]!=size:
                        raise ValueError('Extern/definition size conflict: '+symbol)
                self.sdata_entries.setdefault(symbol,size)
        # Pinned _uses_gp understands symbol+N and symbol+-N, but not symbol-N.
        # Fail closed for that unresolved small-extern shape, rather than
        # silently emitting a store with the same load-delay defect.
        small={symbol for symbol,size in externs.items() if 0<size<=self.sdata_limit}
        for line in self.lines:
            text=maspsx.strip_comments(line)
            pieces=text.split(None,1)
            if len(pieces)!=2 or pieces[0] not in (*maspsx.load_mnemonics,*maspsx.store_mnemonics,'la'):
                continue
            # Preserve the lexical operand: whitespace/minus forms can evade
            # the pinned parser's basename lookup even when GNU as accepts them.
            if ',' not in pieces[1]:continue
            operand=pieces[1].split(',',1)[1].strip()
            for symbol in small:
                match=re.match(r'^'+re.escape(symbol)+r'(?![A-Za-z_0-9.$])(.*)$',operand)
                if not match:continue
                suffix=match[1]
                if suffix.lstrip().startswith('-'):
                    raise ValueError('Unsupported small-extern minus form: '+operand)
                if suffix and not re.fullmatch(r'\+-?[0-9]+',suffix):
                    raise ValueError('Unsupported small-extern operand form: '+operand)

def gas_reorder(args):
    # Some SDK objects use assembler scheduling in .set reorder regions.
    # Keep the PsyQ MOVE expansion (GNU as would use OR), then let the
    # assembler handle all other macros, hazards and delay slots.
    if len(args) != 5 or args[:4] != [
            '--aspsx-version=2.77', '--run-assembler', '--gas-reorder', '-o']:
        raise ValueError("GNU reorder mode requires a standalone assembler invocation")
    source = re.sub(
        r'(?m)^([ \t]*)move[ \t]+(\$\w+),[ \t]*(\$\w+)(?=[ \t]*(?:#|$))',
        r'\1addu\t\2,\3,$0', sys.stdin.read())
    subprocess.run(['mipsel-linux-gnu-as', '-EL', '-G0', '-O2', '-march=r3000',
                    '-mabi=32', '-o', args[-1]], input=source, text=True, check=True)


def main():
    if '--gas-reorder' in sys.argv:
        return gas_reorder(sys.argv[1:])
    global PIC_LOCAL_JUMPS,PIC_LOCAL_CALLS,ABSOLUTE_EXTERNS,MFHI_LOAD_HAZARD,MODULE_BASE_SYMBOLS
    global GAS_INDEXED_LOADS
    if '--gas-indexed-loads' in sys.argv:
        sys.argv.remove('--gas-indexed-loads')
        GAS_INDEXED_LOADS=True
    if '--unaligned-load-delay' in sys.argv:
        # GCC 2.8.1 can emit ULW/USW for packed C fields. Their little-endian
        # expansions end in LWR and start with SWL. Use the same load-delay
        # analysis as the individual instructions, including a dependent store.
        sys.argv.remove('--unaligned-load-delay')
        maspsx.load_mnemonics.add('ulw')
        maspsx.store_mnemonics.add('usw')
    if '--pic-local-jumps' in sys.argv:
        sys.argv.remove('--pic-local-jumps')
        PIC_LOCAL_JUMPS=True
    if '--mfhi-load-hazard' in sys.argv:
        sys.argv.remove('--mfhi-load-hazard')
        MFHI_LOAD_HAZARD=True
    for arg in list(sys.argv):
        if arg.startswith('--pic-local-calls='):
            sys.argv.remove(arg)
            names=tuple(arg.split('=',1)[1].split(','))
            if not all(re.fullmatch(r'[A-Za-z_][A-Za-z_0-9]*',name) for name in names):
                raise ValueError('Invalid --pic-local-calls name list: '+arg)
            PIC_LOCAL_CALLS=names
            # BAL is a branch with a delay slot like the JAL it replaces: let maspsx
            # give it the same reorder-mode delay-slot NOP (without this an unfilled
            # BAL slot silently takes the next instruction, e.g. a following branch).
            maspsx.jump_mnemonics.add('bal')
        if arg.startswith('--module-base-symbols='):
            sys.argv.remove(arg)
            names=tuple(arg.split('=',1)[1].split(','))
            if not all(re.fullmatch(r'[A-Za-z_][A-Za-z_0-9]*',name) for name in names):
                raise ValueError('Invalid --module-base-symbols name list: '+arg)
            MODULE_BASE_SYMBOLS=names
        if arg.startswith('--absolute-externs='):
            sys.argv.remove(arg)
            names=tuple(arg.split('=',1)[1].split(','))
            if not all(re.fullmatch(r'[A-Za-z_][A-Za-z_0-9]*',name) for name in names):
                raise ValueError('Invalid --absolute-externs name list: '+arg)
            ABSOLUTE_EXTERNS=names
    if GAS_INDEXED_LOADS and MODULE_BASE_SYMBOLS:
        raise ValueError('Indexed absolute loads conflict with module-base addressing')
    maspsx.MaspsxProcessor=ExternAwareProcessor
    runpy.run_path(str(TOOL/'maspsx.py'),run_name='__main__')

if __name__=='__main__':main()
