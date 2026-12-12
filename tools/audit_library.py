"""Audit: no PsyQ library code is credited as game C or game assembly in any scope.

Library code can hide in MAIN, in the BIN/*.OVL overlays and in the mission/BNR modules under a
game-side name (SF1 found 25 MOVIE rows, SF3 11 MAIN and 24 MOVIE rows). This audit covers every
credited row of config/sf2_functions.json, config/shared_functions.json (MAIN),
config/overlay_functions.json (INIT/MENU/MOVIE/TITLE) and config/mission_overlay_functions.json
(MISSION/*.OVL and BNR/*.BNR).

Local mode (PsyQ 4.4 LIB directory in SF_PSYQ_LIB or --lib, retail inputs under analysis/):
  * every whole PsyQ module .text of 64 bytes or more is placed byte-level in every target,
    relocation-aware (relocated words keep only their instruction bits, KEEP masks as in
    tools/match_sdk.py); a credited row overlapping a placement fails;
  * MOVIE also carries the DecDCToutCallback and MemCardUnformat symbol spans,
    including the private helpers after each final export and excluding the
    two trailing alignment words of LIBMCRD;
  * a row whose retail body equals the start of a library routine of the same name fails;
  * a row of 32 bytes or more whose whole body equals a whole library routine of another name
    fails when every call in that library routine reaches the retail address of its callee in
    SDK scope (unverified matches are generic wrapper shapes such as jal + jr ra, not identity);
  * MAIN rows inside the PsyQ code ranges of config/sdk_ranges.json are the separately identified
    SDK-library credit (the main_sdk view) and are exempt; ALLOWED rows carry their evidence.
  * the placements found must equal config/library_placements.json (--write refreshes it).
CI mode (--verify, no SDK or retail files): every credited row is checked against the recorded
placements, against the routines credited in SDK scope (config/sdk_functions.json: overlap or
same name) and against the MAIN PsyQ code ranges (config/sdk_ranges.json).
Library routines belong in SDK scope or are not credited. Nothing from the SDK is committed:
the placement record holds module names and offsets only.

Usage: python tools/audit_library.py [--lib DIR] [--write] | --verify
"""
import argparse
import json
import os
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
KEEP = {0x4A: 0xFC000000, 0x52: 0xFFFF0000, 0x54: 0xFFFF0000, 0x64: 0xFFFF0000, 0x10: 0}
MIN_MODULE = 64
MIN_WHOLE = 32
MAIN_LOAD = 0x80010000
MAIN_IMAGE = 'analysis/disc1/extracted/SCUS_944.51'
RECORD = ROOT / 'config/library_placements.json'
ALLOWED = {
    'snd_CDPosToLong': 'Sound-code copy at 0x800F9A94 (989snd, between snd_ routines) whose 128-byte body equals '
                       'LIBCD CdPosToInt / LIBDS DsPosToInt; the library CdPosToInt itself is linked separately at '
                       '0x800F836C inside the PsyQ code range, so this is a copy compiled with the game (as SF1 '
                       'CDPosToLong), not the library routine.',
}


def load(name):
    return json.loads((ROOT / 'config' / name).read_text(encoding='utf-8'))


def words(data):
    return list(struct.unpack_from(f'<{len(data) // 4}I', data))


def masked(data, patches):
    w = words(data)
    mask = [0xFFFFFFFF] * len(w)
    for offset, kind, _ in patches:
        if 0 <= offset // 4 < len(mask):
            mask[offset // 4] &= KEEP.get(kind, 0)
    return w, mask


def library(lib_dir):
    """(modules, routines): whole .text sections and per-symbol routines, masked."""
    import psyq_lib
    modules, routines = [], []
    for path in sorted(Path(lib_dir).iterdir()):
        if path.suffix.upper() != '.LIB':
            continue
        for module in psyq_lib.parse_lib(path.read_bytes()):
            obj = module.obj
            for sid, sec in obj.sections.items():
                if sec.name != '.text' or not sec.data:
                    continue
                label = f'{path.name.upper()}:{module.name}'
                if len(sec.data) >= MIN_MODULE:
                    modules.append((label,) + masked(bytes(sec.data), sec.patches))
                symbols = [(off, name) for name, s, off in list(obj.xdefs.values()) + obj.locals
                           if s == sid and off is not None and off < len(sec.data)]
                starts = sorted({off for off, _ in symbols} | {0, len(sec.data)})
                for off, name in symbols:
                    end = next(s for s in starts if s > off)
                    patches = [(o - off, t, e) for o, t, e in sec.patches if off <= o < end]
                    calls = {}
                    for o, t, e in patches:
                        if t == 0x4A:
                            calls[o // 4] = (obj.xrefs.get(e[1]) or (obj.xdefs.get(e[1]) or (None,))[0]
                                             if e[0] == 'sym' else None)
                    routines.append((f'{label}/{name}', name) + masked(bytes(sec.data[off:end]), patches) + (calls,))
    return modules, routines


def equal(raw, s, w, mask):
    return 0 <= s and s + len(w) <= len(raw) and all(((raw[s + q] ^ w[q]) & mask[q]) == 0 for q in range(len(w)))


def placements(raw, modules):
    """[(start_byte, end_byte, module)] of every whole-module placement in the target words."""
    first = {}
    for i, x in enumerate(raw):
        first.setdefault(x, []).append(i)
    found = set()
    for name, w, mask in modules:
        k = next((q for q in range(len(w)) if mask[q] == 0xFFFFFFFF and w[q] not in (0, 0x03E00008)), None)
        if k is None:
            continue
        for i in first.get(w[k], []):
            if equal(raw, i - k, w, mask):
                found.add((4 * (i - k), 4 * (i - k + len(w)), name))
    return sorted(found)


def targets():
    """[(target, input path, base, rows[(name, start, size)])] in each target's own coordinates."""
    out = []
    main_rows = [(r['name'], int(r['address'], 16), r['size'])
                 for r in load('sf2_functions.json')['functions'] + load('shared_functions.json')['functions']]
    out.append(('MAIN', MAIN_IMAGE, 0x800, MAIN_LOAD, main_rows))
    inputs = {o['file']: o['input'] for o in load('mission_overlay_scope.json')['overlays']}
    inputs.update({m['file']: m['input'] for m in load('bnr_module_scope.json')['modules']})
    for o in load('overlay_code_scope.json')['overlays']:
        inputs[o['file']] = 'analysis/disc1/extracted/' + o['file']
    rows = {}
    # Check storage ownership but retain full allocations for overlap tests.
    from overlay_progress import mission_functions
    for functions in (load('overlay_functions.json')['functions'], mission_functions()):
        for r in functions:
            rows.setdefault(r['target_file'], []).append((r['name'], int(r['target_file_offset'], 16), r['size']))
    for f in sorted(inputs):
        out.append((f, inputs[f], 0, 0, rows.get(f, [])))
    return out


def overlaps(rows, placed):
    return [f'{name} 0x{a:X} ({size} B) lies in PsyQ module {m} placed at 0x{s:X}-0x{e:X}'
            for name, a, size in rows for s, e, m in placed if s < a + size and a < e]


def sdk_ranges():
    return [(int(r['start'], 16), int(r['end'], 16)) for r in load('sdk_ranges.json')['ranges']]


def exempt(target, name, a, size, ranges):
    return name in ALLOWED or (target == 'MAIN' and any(s <= a and a + size <= e for s, e in ranges))


def sdk_addresses(ranges):
    """Retail addresses of routines in SDK scope: config/sdk_functions.json plus MAIN rows in the PsyQ ranges."""
    out = {r['symbol']: int(r['address'], 16) for r in load('sdk_functions.json')['functions']}
    for r in load('sf2_functions.json')['functions'] + load('shared_functions.json')['functions']:
        a = int(r['address'], 16)
        if any(s <= a and a + r['size'] <= e for s, e in ranges):
            out.setdefault(r['name'], a)
    return out


def calls_verified(w, calls, addresses):
    for i, callee in calls.items():
        target = addresses.get(callee)
        if target is None or (((w[i] & 0x3FFFFFF) << 2) | 0x80000000) != target:
            return False
    return True


def ci_errors(record=None):
    record = record if record is not None else json.loads(RECORD.read_text(encoding='utf-8'))
    errors, checked = [], 0
    sdk = load('sdk_functions.json')['functions']
    sdk_spans = [(int(r['address'], 16), int(r['address'], 16) + r['size'], r['name']) for r in sdk]
    sdk_names = {r['name'] for r in sdk} | {r.get('symbol') for r in sdk}
    ranges = sdk_ranges()
    for target, _, _, load_address, rows in targets():
        checked += len(rows)
        placed = [(int(p['start'], 16), int(p['end'], 16), p['module']) for p in record['targets'].get(target, [])]
        game = [r for r in rows if not exempt(target, r[0], r[1], r[2], ranges)]
        errors += [f'{target}: {e}' for e in overlaps(game, placed)]
        if target == 'BIN/MOVIE.OVL':
            import movie_sdk
            overlay, = (o for o in load('overlay_code_scope.json')['overlays'] if o['file'] == target)
            movie_sdk.entries(overlay)
            movie_sdk.c_entries(overlay)
            movie_sdk.asm_entries(overlay)
            errors += [f'{target}: {e}' for e in overlaps(game, [(0x13F0, 0x4580, "MOVIE SDK")])]
        if target != 'MAIN':
            continue
        for name, a, size in rows:
            for s, e, n in sdk_spans:
                if a < e and s < a + size:
                    errors.append(f'MAIN: {name} 0x{a:X} overlaps SDK-scope routine {n}')
        for name, a, size in game:
            for s, e in ranges:
                if a < e and s < a + size:
                    errors.append(f'MAIN: {name} 0x{a:X} straddles the PsyQ code range 0x{s:X}-0x{e:X}')
            if name in sdk_names:
                errors.append(f'MAIN: {name} 0x{a:X} has the name of an SDK-scope routine outside the PsyQ ranges')
    return errors, checked


def found_abs(found, load_address):
    return [(s + load_address, e + load_address, m) for s, e, m in found]


def scan(lib_dir):
    modules, routines = library(lib_dir)
    ranges = sdk_ranges()
    addresses = sdk_addresses(ranges)
    by_name, whole = {}, {}
    for label, name, w, mask, calls in routines:
        by_name.setdefault(name, []).append((label, w, mask))
        if len(w) * 4 >= MIN_WHOLE:
            k = next((q for q in range(len(w)) if mask[q] == 0xFFFFFFFF and w[q] not in (0, 0x03E00008)), None)
            if k is not None:
                whole.setdefault((len(w), k, w[k]), []).append((label, name, w, mask, calls))
    record, errors, checked = {'targets': {}}, [], 0
    for target, path, base, load_address, rows in targets():
        data = (ROOT / path).read_bytes()[base:]
        raw = words(data)
        found = placements(raw, modules)
        if target == 'BIN/MOVIE.OVL':
            # The linker omitted earlier exports in both PsyQ modules. Their
            # last exports still include the private helpers up to the next module.
            tail = [(label, w, mask) for label, _, w, mask, _ in routines
                    if label == 'LIBPRESS.LIB:LIBPRESS/DecDCToutCallback']
            for label, _, w, mask, _ in routines:
                if label == 'LIBMCRD.LIB:LIBMCRD/MemCardUnformat':
                    # The 4.4 object ends in JR RA, its delay slot, then two
                    # alignment words. Retail InitCARD immediately follows the slot.
                    if len(w) != 134 or w[-4] != 0x03E00008 or w[-2:] != [0, 0]:
                        raise ValueError('Unexpected PsyQ 4.4 MemCardUnformat span')
                    tail.append((label, w[:-2], mask[:-2]))
            found = sorted(found + placements(raw, tail))
        record['targets'][target] = [{'module': m, 'start': f'0x{s + load_address:X}', 'end': f'0x{e + load_address:X}'}
                                     for s, e, m in found]
        checked += len(rows)
        game = [r for r in rows if not exempt(target, r[0], r[1], r[2], ranges)]
        errors += [f'{target}: {e}' for e in overlaps(game, found_abs(found, load_address))]
        for name, a, size in game:
            w = raw[(a - load_address) // 4:(a - load_address + size) // 4]
            for label, lw, lm in by_name.get(name, []):
                if len(lw) <= len(w) and equal(w, 0, lw, lm):
                    errors.append(f'{target}: {name} 0x{a:X} ({size} B) equals library routine {label}')
            if size >= MIN_WHOLE:
                for k in range(len(w)):
                    for label, lname, lw, lm, calls in whole.get((len(w), k, w[k]), []):
                        if lname != name and equal(w, 0, lw, lm) and calls_verified(w, calls, addresses):
                            errors.append(f'{target}: {name} 0x{a:X} ({size} B) equals whole library routine {label}')
    return record, sorted(set(errors)), checked


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('--lib', default=os.environ.get('SF_PSYQ_LIB'))
    parser.add_argument('--verify', action='store_true', help='CI mode: recorded placements and SDK scope only')
    parser.add_argument('--write', action='store_true', help='refresh config/library_placements.json')
    args = parser.parse_args()
    errors, checked = ci_errors() if RECORD.exists() and not args.write else ([], 0)
    placed = None
    if not args.verify:
        if not args.lib or not Path(args.lib).is_dir():
            sys.exit('SF_PSYQ_LIB (or --lib) must name the PsyQ 4.4 LIB directory; use --verify without it')
        import movie_sdk
        movie_sdk.rebuild((ROOT / "analysis/disc1/extracted" / movie_sdk.FILE).read_bytes(), Path(args.lib))
        record, more, checked = scan(args.lib)
        placed = sum(len(v) for v in record['targets'].values())
        for target, found in record['targets'].items():
            for p in found:
                print(f"{target}: {p['module']} placed at {p['start']}-{p['end']}")
        if args.write:
            RECORD.write_text(json.dumps({
                'schema_version': 1,
                'method': 'tools/audit_library.py: whole PsyQ 4.4 module .text (>= 64 B) placed byte-level, relocation-aware, plus the LIBPRESS DecDCToutCallback and LIBMCRD MemCardUnformat spans in MOVIE; '
                          'MAIN coordinates are RAM addresses, every other target uses file offsets',
                'targets': record['targets']}, indent=2) + '\n', encoding='utf-8')
            errors = ci_errors(record)[0]
        elif record['targets'] != json.loads(RECORD.read_text(encoding='utf-8'))['targets']:
            errors.append('config/library_placements.json differs from the placements found (rerun with --write)')
        errors += more
    for e in sorted(set(errors)):
        print('LIBRARY AS GAME CODE:', e)
    print(json.dumps({'library_audit_errors': len(set(errors)), 'rows_checked': checked, 'placed_modules': placed}))
    if errors:
        raise SystemExit(1)


if __name__ == '__main__':
    main()
