"""Disassemble and assemble Syphon Filter 2 level scripts (<LEVEL>.SS).

A .SS file is a list of script records interpreted by MAIN (ScriptInit loads
them; iScriptEvent dispatches events; ssBlockExecute runs command blocks;
ssEvaluateIf evaluates conditions). The text form decodes every record into
named commands and conditions from the executable's ssCmdArray/ssCondArray
tables (src/data/script_commands.c, src/data/script_conditions.c), and the assembler
rebuilds the container byte for byte. See docs/LEVEL_SCRIPTS.md for the
format. Game bytes are read from the extracted analysis/level_scripts inputs.

  python tools/level_script_asm.py --survey            round-trip every extracted .SS
  python tools/level_script_asm.py --disassemble [N..] write src/scripts/<N>.ss (exact only)
  python tools/level_script_asm.py --verify            assemble every tracked source and
                                                       check config/level_script_scope.json
"""

import argparse
import hashlib
import json
import re
import struct
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SCOPE = ROOT / "config/level_script_scope.json"
SOURCES = ROOT / "src/scripts"


def load_table(path, name):
    text = (ROOT / path).read_text(encoding="utf-8")
    body = text[text.index(f"{name}["):]
    body = body[body.index("{") + 1:body.index("};")]
    rows = re.findall(r"\{\s*(\w+),\s*(-?\d+),\s*(-?\d+)\s*\}", body)
    return [(fn, int(a), int(b)) for fn, a, b in rows]


COMMANDS = load_table("src/data/script_commands.c", "ssCmdArray")
CONDITIONS = load_table("src/data/script_conditions.c", "ssCondArray")


def index_of(table):
    names = {}
    for i, (fn, _, _) in enumerate(table):
        names.setdefault(fn, i)
    return names


CMD_INDEX, COND_INDEX = index_of(COMMANDS), index_of(CONDITIONS)
TEXT_OPS = {0xFC: "message", 0xFA: "subtitle", 0xF9: "subtitle_wait"}
TEXT_CODES = {v: k for k, v in TEXT_OPS.items()}
COND_FLAGS = [(0x80, "not"), (0x40, "and"), (0x20, "or"), (0x08, "all"), (0x04, "any")]
ALIASES = {0x1FFF: "THIS", 0x1FFE: "NPCS"}
ALIAS_VALUES = {v: k for k, v in ALIASES.items()}


class Undecodable(ValueError):
    pass


def table_name(table, names, index):
    fn = table[index][0]
    return fn if names[fn] == index else f"{fn}@{index}"


def lookup(name, names, table):
    if "@" in name:
        base, index = name.split("@")
        if table[int(index)][0] != base:
            raise ValueError(f"table entry {index} is not {base}")
        return int(index)
    return names[name]


def operand(value):
    return ALIASES.get(value, f"0x{value:04X}")


def number(token):
    if token in ALIAS_VALUES:
        return ALIAS_VALUES[token]
    return int(token[1:]) if token.startswith("#") else int(token, 0)


def words_text(hw):
    return " ".join(f"0x{w:04X}" for w in hw)


def escape(text):
    out = []
    for c in text:
        if c in (34, 92):
            out.append("\\" + chr(c))
        elif 32 <= c <= 126:
            out.append(chr(c))
        else:
            out.append(f"\\x{c:02X}")
    return "".join(out)


def unescape(text):
    out, i = bytearray(), 0
    while i < len(text):
        if text[i] == "\\":
            if text[i + 1] == "x":
                out.append(int(text[i + 2:i + 4], 16))
                i += 4
            else:
                out.append(ord(text[i + 1]))
                i += 2
        else:
            out.append(ord(text[i]))
            i += 1
    return bytes(out)


def text_payload(hw):
    raw = struct.pack(f"<{len(hw)}H", *hw)
    text, _, rest = raw.partition(b"\0")
    if rest.strip(b"\0"):
        return None
    minimal = (len(text) + 2) // 2
    return '"' + escape(text) + '"' + ("" if minimal == len(hw) else f" {len(hw)}")


# ---------------------------------------------------------------- decoding

def decode_conditions(hw, pos, end, out, indent):
    while pos < end:
        c = hw[pos]
        hi, lo = c >> 8, c & 0xFF
        if not hi & 0x80 or hi >= 0xF9:
            raise Undecodable(f"bad condition word {c:04X}")
        index = hi & 0x3F
        if index >= len(CONDITIONS):
            raise Undecodable("condition index out of range")
        nargs = 2 if CONDITIONS[index][2] != 255 else 1
        if pos + 1 + nargs > end:
            raise Undecodable("truncated condition")
        flags = [name for bit, name in COND_FLAGS if lo & bit]
        rest = (c & 0x4000) | (lo & 0x13)
        if rest:
            flags.append(f"x=0x{rest:04X}")
        args = [operand(a) for a in hw[pos + 1:pos + 1 + nargs]]
        out.append(f"{indent}cond {table_name(CONDITIONS, COND_INDEX, index)} "
                   + " ".join(args + (["/" + ",".join(flags)] if flags else [])))
        pos += 1 + nargs


def decode_one(hw, pos, end, out, indent):
    h = hw[pos]
    hi, lo = h >> 8, h & 0xFF
    if h == 0xFF00:
        out.append(f"{indent}end")
        return pos + 1
    if hi in TEXT_OPS:
        if lo < 1 or pos + lo > end:
            raise Undecodable("bad text length")
        payload = hw[pos + 1:pos + lo]
        text = text_payload(payload)
        out.append(f"{indent}{TEXT_OPS[hi]} " + (text if text else ".words " + words_text(payload)))
        return pos + lo
    if hi == 0xFD:
        if lo < 1 or pos + lo > end:
            raise Undecodable("bad else length")
        sub = [f"{indent}skip"]
        decode_strict(hw, pos + 1, pos + lo, sub, indent + "  ")
        sub.append(f"{indent}endskip")
        out += sub
        return pos + lo
    if hi == 0xFE:
        if pos + 1 >= end:
            raise Undecodable("truncated if")
        skip = hw[pos + 1]
        if skip < 2 or lo < skip or pos + lo > end:
            raise Undecodable("bad if lengths")
        sub = [f"{indent}if"]
        decode_conditions(hw, pos + 2, pos + skip, sub, indent + "  ")
        sub.append(f"{indent}then")
        last = pos + lo - 1
        if lo > skip and hw[last] >> 8 == 0xFD and last + (hw[last] & 0xFF) <= end:
            # if/else: the if length includes the else jump, which skips the else body
            try:
                body = []
                decode_strict(hw, pos + skip, last, body, indent + "  ")
                body.append(f"{indent}else")
                stop = last + (hw[last] & 0xFF)
                decode_strict(hw, pos + lo, stop, body, indent + "  ")
                out += sub + body + [f"{indent}endif"]
                return stop
            except Undecodable:
                pass
        decode_strict(hw, pos + skip, pos + lo, sub, indent + "  ")
        sub.append(f"{indent}endif")
        out += sub
        return pos + lo
    index = hi & 0x7F
    if index >= len(COMMANDS):
        raise Undecodable("command index out of range")
    has2 = COMMANDS[index][2] != 255
    pos += 1
    residual = 0
    if lo & 0x80:
        parts = [f"#{lo & 0x7F}"]
    else:
        if pos >= end:
            raise Undecodable("truncated command")
        parts = [operand(hw[pos])]
        pos += 1
        residual = lo
    if has2:
        if not lo & 0x80 and lo & 0x40:
            parts.append(f"#{lo & 0x3F}")
            residual = 0
        else:
            if pos >= end:
                raise Undecodable("truncated command")
            parts.append(operand(hw[pos]))
            pos += 1
    if residual:
        parts.append(f"/lo=0x{residual:02X}")
    out.append(f"{indent}{'!' if hi & 0x80 else ''}{table_name(COMMANDS, CMD_INDEX, index)} "
               + " ".join(parts))
    return pos


def decode_strict(hw, pos, end, out, indent):
    while pos < end:
        pos = decode_one(hw, pos, end, out, indent)


def decode_block(hw, pos, end, out, indent):
    while pos < end:
        start = len(out)
        try:
            pos = decode_one(hw, pos, end, out, indent)
        except Undecodable as error:
            del out[start:]
            out.append(f"{indent}.word {words_text(hw[pos:end])}  ; undecodable: {error}")
            return


def disassemble(data, label):
    count = struct.unpack_from("<I", data)[0]
    offsets = struct.unpack_from(f"<{count}I", data, 4)
    out = [f"; {label}: {count} level scripts (format: docs/LEVEL_SCRIPTS.md)", ""]
    cursor = 4 + 4 * count
    for offset in offsets:
        if offset != cursor:
            raise Undecodable("records are not contiguous")
        rec = data[offset:]
        flags, zero, ev, da, ti, nm, w6, w7, size = struct.unpack_from("<9I", rec)
        tc = flags >> 24
        if (zero or nm != 0x24 or w6 != ti or not 0x24 < da <= ti
                or ev != (ti + 2 * tc + 3) & ~3 or size % 4 or size < ev):
            raise Undecodable("unexpected record header")
        field = rec[0x24:da]
        name, _, pad = field.partition(b"\0")
        if pad.strip(b"\0") or not name:
            raise Undecodable("name field")
        out.append(f"script {name.decode('latin-1')}")
        out.append(f"  flags 0x{flags:08X}")
        if len(field) != (len(name) + 4) & ~3:
            out.append(f"  namefield {len(field)}")
        if ti > da:
            out.append("  data " + words_text(struct.unpack_from(f"<{(ti - da) // 2}H", rec, da)))
        if tc:
            out.append("  timers " + " ".join(str(t) for t in struct.unpack_from(f"<{tc}h", rec, ti)))
        tpad = rec[ti + 2 * tc:ev]
        if tpad.strip(b"\0"):
            out.append(f"  timerpad 0x{int.from_bytes(tpad, 'little'):04X}")
        hw = struct.unpack_from(f"<{(size - ev) // 2}H", rec, ev)
        pos, entries = 0, []
        while pos < len(hw) and hw[pos] >> 8 != 0xFF:
            entries.append(pos)
            length = hw[pos] & 0xFF
            if length < 2 or pos + length > len(hw):
                raise Undecodable("bad event entry")
            pos += length
        if pos >= len(hw):
            raise Undecodable("no event table end")
        terminator = hw[pos]
        starts = [e + 2 for e in entries]
        rel = w7 - ev
        inside = [k for k, e in enumerate(entries) if e + 2 <= rel // 2 < e + (hw[e] & 0xFF)]
        if rel >= 0 and rel % 2 == 0 and inside:
            k = inside[0]
            delta = rel // 2 - starts[k]
            out.append(f"  start event {k}" + (f" +{delta}" if delta else ""))
        elif 0 <= rel <= 2 * len(hw) and rel % 2 == 0:
            out.append(f"  start events +{rel // 2}")
        else:
            out.append(f"  start 0x{w7:X}")
        for e in entries:
            h, flt = hw[e], hw[e + 1]
            tag = h >> 8
            out.append(f"  event {tag & 0x3F} 0x{flt:04X}"
                       + ("" if tag & 0xC0 == 0xC0 else f" /tag=0x{tag & 0xC0:02X}"))
            decode_block(hw, e + 2, e + (h & 0xFF), out, "    ")
            out.append("  endevent")
        if terminator != 0xFF00:
            out.append(f"  eventend 0x{terminator:04X}")
        tail = hw[pos + 1:]
        if any(tail) or len(tail) != (len(hw[:pos + 1]) % 2):
            out.append(f"  tail {words_text(tail)}".rstrip())
        out.append(f"  leftover 0x{struct.unpack_from('<I', rec, size)[0]:08X}")
        out.append("endscript")
        out.append("")
        cursor = offset + size + 4
    return "\n".join(out), cursor


# ---------------------------------------------------------------- assembling

def assemble(text):
    lines = []
    for raw in text.splitlines():
        line = raw.strip()
        if not line.startswith(("message", "subtitle")):
            line = line.split(";", 1)[0].strip()
        if line:
            lines.append(line)
    i = 0

    def block(stop):
        nonlocal i
        words = []
        while lines[i].split()[0] not in stop:
            line = lines[i]
            tokens = line.split()
            head = tokens[0]
            i += 1
            if head == "end":
                words.append(0xFF00)
            elif head == ".word":
                words += [int(t, 0) for t in tokens[1:]]
            elif head in TEXT_CODES:
                rest = line[len(head):].strip()
                if rest.startswith(".words"):
                    payload = [int(t, 0) for t in rest.split()[1:]]
                else:
                    m = re.fullmatch(r'"((?:[^"\\]|\\.)*)"(?:\s+(\d+))?', rest)
                    raw = unescape(m.group(1))
                    n = int(m.group(2)) if m.group(2) else (len(raw) + 2) // 2
                    raw = raw + bytes(2 * n - len(raw))
                    payload = list(struct.unpack(f"<{n}H", raw))
                words += [(TEXT_CODES[head] << 8) | (len(payload) + 1)] + payload
            elif head == "skip":
                body = block(("endskip",))
                i += 1
                words += [0xFD00 | (len(body) + 1)] + body
            elif head == "if":
                conds = []
                while lines[i].split()[0] == "cond":
                    t = lines[i].split()
                    flags = t[-1][1:].split(",") if t[-1].startswith("/") else []
                    args = t[2:-1] if flags else t[2:]
                    c = 0x8000 | (lookup(t[1], COND_INDEX, CONDITIONS) << 8)
                    for f in flags:
                        c |= int(f[2:], 0) if f.startswith("x=") else dict((n, b) for b, n in COND_FLAGS)[f]
                    conds += [c] + [number(a) for a in args]
                    i += 1
                if lines[i] != "then":
                    raise ValueError("if without then")
                i += 1
                body = block(("endif", "else"))
                skip = 2 + len(conds)
                if lines[i] == "else":
                    i += 1
                    other = block(("endif",))
                    body = body + [0xFD00 | (len(other) + 1)]
                    words += [0xFE00 | (skip + len(body)), skip] + conds + body + other
                else:
                    words += [0xFE00 | (skip + len(body)), skip] + conds + body
                i += 1
            else:
                index = lookup(head.lstrip("!"), CMD_INDEX, COMMANDS)
                args = [t for t in tokens[1:] if not t.startswith("/")]
                lo, tail = 0, []
                if args[0].startswith("#"):
                    lo = 0x80 | number(args[0])
                else:
                    tail.append(number(args[0]))
                if len(args) > 1:
                    if args[1].startswith("#"):
                        lo |= 0x40 | number(args[1])
                    else:
                        tail.append(number(args[1]))
                for t in tokens[1:]:
                    if t.startswith("/lo="):
                        lo |= int(t[4:], 0)
                words += [(((0x80 if head.startswith("!") else 0) | index) << 8) | lo] + tail
        return words

    records = []
    while i < len(lines):
        if lines[i].startswith(";"):
            i += 1
            continue
        if lines[i].split()[0] != "script":
            raise ValueError(f"expected script, got {lines[i]}")
        name = lines[i].split(None, 1)[1].encode("latin-1")
        flags = int(lines[i + 1].split()[1], 0)
        i += 2
        field = (len(name) + 4) & ~3
        data, timers, tpad, start, events = [], [], 0, ["event", "0"], []
        eventend, tail = 0xFF00, None
        while True:
            t = lines[i].split()
            if t[0] == "namefield":
                field = int(t[1])
            elif t[0] == "data":
                data = [int(x, 0) for x in t[1:]]
            elif t[0] == "timers":
                timers = [int(x) for x in t[1:]]
            elif t[0] == "timerpad":
                tpad = int(t[1], 0)
            elif t[0] == "start":
                start = t[1:]
            else:
                break
            i += 1
        while lines[i].split()[0] == "event":
            t = lines[i].split()
            tag = int(t[3][5:], 0) if len(t) > 3 else 0xC0
            i += 1
            body = block(("endevent",))
            i += 1
            events.append([((tag | int(t[1])) << 8) | (len(body) + 2), int(t[2], 0)] + body)
        t = lines[i].split()
        if t[0] == "eventend":
            eventend = int(t[1], 0)
            i += 1
            t = lines[i].split()
        if t[0] == "tail":
            tail = [int(x, 0) for x in t[1:]]
            i += 1
            t = lines[i].split()
        leftover = int(t[1], 0)
        if lines[i + 1] != "endscript":
            raise ValueError("expected endscript")
        i += 2
        if len(timers) != flags >> 24:
            raise ValueError(f"{name}: timer count does not match flags")
        da = 0x24 + field
        ti = da + 2 * len(data)
        ev = (ti + 2 * len(timers) + 3) & ~3
        hw = [w for e in events for w in e] + [eventend]
        if tail is None:
            tail = [0] if len(hw) % 2 else []
        hw += tail
        size = ev + 2 * len(hw)
        if start[0] == "events":
            w7 = ev + 2 * int(start[1])
        elif start[0] == "event":
            k = int(start[1])
            delta = int(start[2]) if len(start) > 2 else 0
            w7 = ev + 2 * (sum(len(e) for e in events[:k]) + 2 + delta)
        else:
            w7 = int(start[0], 0)
        rec = bytearray(struct.pack("<9I", flags, 0, ev, da, ti, 0x24, ti, w7, size))
        rec += name + bytes(field - len(name))
        rec += struct.pack(f"<{len(data)}H", *data) + struct.pack(f"<{len(timers)}h", *timers)
        rec += tpad.to_bytes(ev - len(rec), "little")
        rec += struct.pack(f"<{len(hw)}H", *hw) + struct.pack("<I", leftover)
        records.append(bytes(rec))
    offsets, cursor = [], 4 + 4 * len(records)
    for rec in records:
        offsets.append(cursor)
        cursor += len(rec)
    return struct.pack(f"<{len(records) + 1}I", len(records), *offsets) + b"".join(records)


def scope_rows():
    return json.loads(SCOPE.read_text(encoding="utf-8"))["scripts"]


def verify_sources():
    """Assemble every src/scripts/<LEVEL>.ss; return {file name: bytes} of exact files."""
    exact = {}
    for row in scope_rows():
        source = SOURCES / (row["id"] + ".ss")
        if not source.exists():
            continue
        built = assemble(source.read_text(encoding="latin-1"))
        if len(built) != row["size"] or hashlib.sha256(built).hexdigest() != row["sha256"]:
            raise SystemExit(f"{row['id']}: assembled bytes differ from retail")
        exact[row["id"]] = len(built)
    return exact


def main():
    parser = argparse.ArgumentParser(description=__doc__,
                                     formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--survey", action="store_true")
    parser.add_argument("--disassemble", metavar="NAME", nargs="*")
    parser.add_argument("--verify", action="store_true")
    args = parser.parse_args()
    if args.verify:
        exact = verify_sources()
        print(json.dumps({"level_scripts_verified": len(exact), "bytes": sum(exact.values())}))
        return
    for row in scope_rows():
        stem = row["id"]
        if args.disassemble and stem not in args.disassemble:
            continue
        data = (ROOT / row["input"]).read_bytes()[:row["size"]]
        try:
            text, used = disassemble(data, row["file"])
            exact = used == len(data) and assemble(text) == data
        except Undecodable as error:
            print(f"{stem}: undecodable ({error})")
            continue
        print(f"{stem}: {'round-trip exact' if exact else 'MISMATCH'}; raw runs: {text.count('.word ')}")
        if exact and args.disassemble is not None:
            SOURCES.mkdir(parents=True, exist_ok=True)
            (SOURCES / f"{stem}.ss").write_text(text, encoding="latin-1", newline="\n")


if __name__ == "__main__":
    main()
