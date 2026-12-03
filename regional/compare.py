"""Function-level relocation-masked comparison of an SF2 build against US retail.

Research only: produces counts of identical / relocated-only / immediate-only /
changed / US-only / region-only spans. Usage (local inputs only):
  python regional/compare.py US_EXE OTHER_EXE [--json OUT]
"""

import argparse
import json
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from mips_align import Index, exe_payload, masked, startup_gp, words  # noqa: E402

ROOT = Path(__file__).resolve().parents[1]
US_START, US_END = 0x80010000, 0x801087DC


def jal_targets(ws, base, lo, hi):
    out = set()
    for i, w in enumerate(ws):
        if w >> 26 == 3:
            t = ((base + 4 * i + 4) & 0xF0000000) | ((w & 0x03FFFFFF) << 2)
            if lo <= t < hi:
                out.add(t)
    return out


def return_starts(ws, base, lo, hi):
    """Entries after JR RA + delay slot (skipping zero padding)."""
    out = set()
    for i, w in enumerate(ws):
        if w == 0x03E00008:
            k = i + 2
            while k < len(ws) and ws[k] == 0:
                k += 1
            a = base + 4 * k
            if lo <= a < hi:
                out.add(a)
    return out


def spans(entries, end):
    entries = sorted(entries)
    return [(a, b - a) for a, b in zip(entries, entries[1:] + [end])]


def imm_only(a, b):
    if len(a) != len(b):
        return False
    for x, y in zip(a, b):
        if x != y and (x >> 16 != y >> 16 or x >> 26 in (0, 2, 3)):
            return False
    return True


def compare(us_raw, rg_raw, extra_us_entries=()):
    load, us = exe_payload(us_raw)
    rload, rg = exe_payload(rg_raw)
    assert load == rload == 0x80010000
    usw, rgw = words(us), words(rg)
    s0 = (US_START - load) // 4
    us_code = usw[s0:(US_END - load) // 4]
    us_entries = jal_targets(usw, load, US_START, US_END) | return_starts(usw, load, US_START, US_END) | {US_START} | {
        a for a in extra_us_entries if US_START <= a < US_END}
    us_spans = spans(us_entries, US_END)
    idx = Index(rgw)
    last_a, last_n = us_spans[-1]
    hits = idx.find(us_code[(last_a - US_START) // 4:])
    if len(hits) != 1:
        raise ValueError(f"cannot locate US code tail in other build: {hits}")
    rg_end = load + 4 * hits[0] + last_n
    rg_code = rgw[s0:(rg_end - load) // 4]
    rg_entries = jal_targets(rgw, load, US_START, rg_end) | return_starts(rgw, load, US_START, rg_end) | {US_START}
    rg_spans = spans(rg_entries, rg_end)
    def seg(ws, start, a, n):
        return ws[(a - start) // 4:(a - start + n) // 4]
    sig = {}
    for j, (a, n) in enumerate(rg_spans):
        sig.setdefault(masked(seg(rg_code, US_START, a, n)), []).append(j)
    pair = {}
    used = set()
    shift = 0
    for i, (a, n) in enumerate(us_spans):
        cands = [j for j in sig.get(masked(seg(us_code, US_START, a, n)), []) if j not in used]
        if not cands:
            continue
        j = min(cands, key=lambda j: abs(rg_spans[j][0] - (a + shift)))
        pair[i] = j
        used.add(j)
        shift = rg_spans[j][0] - a
    # pair leftovers between anchors in order
    anchors = sorted(pair.items())
    changed = {}
    prev_i, prev_j = -1, -1
    for i, j in anchors + [(len(us_spans), len(rg_spans))]:
        ui = [k for k in range(prev_i + 1, i) if k not in pair]
        rj = [k for k in range(prev_j + 1, j) if k not in used]
        if ui and rj:
            if len(ui) == len(rj):
                for x, y in zip(ui, rj):
                    changed[x] = y
            else:
                # greedy: pair equal sizes first, then in order
                pool = list(rj)
                for x in ui:
                    same = [y for y in pool if rg_spans[y][1] == us_spans[x][1]]
                    if same:
                        changed[x] = same[0]
                        pool.remove(same[0])
                rest_u = [x for x in ui if x not in changed]
                for x, y in zip(rest_u, pool):
                    changed[x] = y
                    pool.remove(y) if False else None
        prev_i, prev_j = i, j
    stats = {k: [0, 0] for k in ("identical", "relocated_only", "immediate_only",
                                  "changed", "us_only")}
    rows = []
    for i, (a, n) in enumerate(us_spans):
        u = seg(us_code, US_START, a, n)
        if i in pair:
            b, m = rg_spans[pair[i]]
            r = seg(rg_code, US_START, b, m)
            kind = "identical" if (u == r and a == b) else "relocated_only"
        elif i in changed:
            b, m = rg_spans[changed[i]]
            r = seg(rg_code, US_START, b, m)
            kind = "immediate_only" if imm_only(masked(u), masked(r)) else "changed"
        else:
            b, m, kind = None, 0, "us_only"
        stats[kind][0] += 1
        stats[kind][1] += n
        rows.append({"us": f"0x{a:08X}", "size": n, "kind": kind,
                     "other": None if b is None else f"0x{b:08X}", "other_size": m})
    matched_rg = set(pair.values()) | set(changed.values())
    region_only = [(a, n) for j, (a, n) in enumerate(rg_spans) if j not in matched_rg]
    stats["region_only"] = [len(region_only), sum(n for _, n in region_only)]
    return {
        "us_spans": len(us_spans), "us_code_bytes": US_END - US_START,
        "other_code_end": f"0x{rg_end:08X}", "other_code_bytes": rg_end - US_START,
        "other_gp": f"0x{startup_gp(rgw, load):08X}", "us_gp": f"0x{startup_gp(usw, load):08X}",
        "stats": stats, "rows": rows,
        "region_only": [{"addr": f"0x{a:08X}", "size": n} for a, n in region_only],
    }


def main():
    p = argparse.ArgumentParser()
    p.add_argument("us")
    p.add_argument("other")
    p.add_argument("--json")
    a = p.parse_args()
    extra = set()
    for m in ("shared_functions", "sf2_functions"):
        for f in json.loads((ROOT / "config" / f"{m}.json").read_text(encoding="utf-8"))["functions"]:
            if f.get("scope", "main_core") == "main_core":
                extra.add(int(f["address"], 16))
    r = compare(Path(a.us).read_bytes(), Path(a.other).read_bytes(), extra)
    print(json.dumps({k: v for k, v in r.items() if k not in ("rows", "region_only")}, indent=1))
    if a.json:
        Path(a.json).write_text(json.dumps(r, indent=1), encoding="utf-8")


if __name__ == "__main__":
    main()