"""Relocation-masked MIPS alignment helpers for SF2 regional builds.

Pure standard-library analysis of locally supplied executables. These helpers
locate a US routine in another build and derive that build's linker-symbol
values from the instructions themselves. Nothing here grants matching credit:
only the same tracked C, compiled and linked at the regional address and
compared byte-for-byte with the regional executable, counts.
"""

import hashlib
import struct

LO_OPS = {0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x20, 0x21, 0x22, 0x23,
          0x24, 0x25, 0x26, 0x28, 0x29, 0x2A, 0x2B, 0x2E, 0x32, 0x3A}
ADDR_LO_OPS = {0x09, 0x20, 0x21, 0x23, 0x24, 0x25, 0x28, 0x29, 0x2B, 0x32, 0x3A, 0x22, 0x26, 0x2A, 0x2E}
GP = 28


def sha(data):
    return hashlib.sha256(data).hexdigest()


def sext16(value):
    return value - 0x10000 if value & 0x8000 else value


def words(data):
    return list(struct.unpack_from("<%dI" % (len(data) // 4), data, 0))


def exe_payload(raw):
    load, size = struct.unpack_from("<II", raw, 0x18)
    return load, raw[2048:2048 + size]


def masks(ws):
    """Per-word masks hiding relocation fields: J/JAL targets, LUI immediates,
    GP-relative offsets and low halves paired with a LUI-loaded register."""
    out = []
    live = set()
    for w in ws:
        op, rs, rt = w >> 26, (w >> 21) & 31, (w >> 16) & 31
        m = 0xFFFFFFFF
        if op in (2, 3):
            m = 0xFC000000
        elif op == 0x0F:
            m = 0xFFFF0000
            live.add(rt)
            out.append(m)
            continue
        elif op in ADDR_LO_OPS and (rs == GP or rs in live):
            m = 0xFFFF0000
        # Writes end a register's LUI-address role (loads/ALU into rt, R-type rd).
        if op == 0 and ((w >> 11) & 31) in live and not (
                (w & 63) == 0x21 and ((w >> 11) & 31) in (rs, rt)):
            live.discard((w >> 11) & 31)
        elif op in LO_OPS and op < 0x28 and rt in live and not (op == 0x09 and rs == rt):
            live.discard(rt)
        out.append(m)
    return out


def masked(ws):
    return tuple(w & m for w, m in zip(ws, masks(ws)))


def startup_gp(code_words, load):
    """Return the first LUI/ADDIU|ORI pair that sets $gp."""
    for i, w in enumerate(code_words):
        if w >> 16 == 0x3C1C:
            for j in range(i + 1, min(i + 6, len(code_words))):
                x = code_words[j]
                if x >> 16 in (0x279C, 0x379C):
                    lo = x & 0xFFFF
                    return ((w & 0xFFFF) << 16) + (sext16(lo) if x >> 16 == 0x279C else lo)
    return None


def references(ws, base, gp):
    """List (word index, value) for J/JAL targets, LUI pairs and GP offsets."""
    refs = []
    hi = {}
    for i, w in enumerate(ws):
        op, rs, rt = w >> 26, (w >> 21) & 31, (w >> 16) & 31
        pc = base + 4 * i
        if op in (2, 3):
            refs.append((i, ((pc + 4) & 0xF0000000) | ((w & 0x03FFFFFF) << 2)))
        elif op == 0x0F:
            hi[rt] = w & 0xFFFF
        elif op in ADDR_LO_OPS and rs == GP and gp is not None:
            refs.append((i, (gp + sext16(w & 0xFFFF)) & 0xFFFFFFFF))
        elif op in ADDR_LO_OPS and rs in hi:
            refs.append((i, ((hi[rs] << 16) + sext16(w & 0xFFFF)) & 0xFFFFFFFF))
        elif op == 0x0D and rs in hi:
            refs.append((i, (hi[rs] << 16) | (w & 0xFFFF)))
        if op == 0 and ((w >> 11) & 31) in hi and not (
                (w & 63) == 0x21 and ((w >> 11) & 31) in (rs, rt)):
            hi.pop((w >> 11) & 31)
        elif op in LO_OPS and op < 0x28 and rt in hi and op != 0x0F:
            hi.pop(rt)
    return refs


class Index:
    """Search a word stream for relocation-masked patterns."""

    def __init__(self, ws):
        self.ws = ws
        self.positions = {}

    def find(self, pattern_words):
        pm = masks(pattern_words)
        key = [w & m for w, m in zip(pattern_words, pm)]
        n = len(key)
        hits = []
        ws = self.ws
        # A fully constrained word must occur verbatim. Use the rarest
        # such word to shortlist starts, then apply both original checks.
        fixed = [k for k, mask in enumerate(pm) if mask == 0xFFFFFFFF]
        if fixed:
            if not self.positions:
                for i, word in enumerate(ws):
                    self.positions.setdefault(word, []).append(i)
            pivot = min(fixed, key=lambda k: len(self.positions.get(key[k], ())))
            starts = (i - pivot for i in self.positions.get(key[pivot], ())
                      if pivot <= i <= len(ws) - n + pivot)
        else:
            starts = range(len(ws) - n + 1)
        for start in starts:
            seg = ws[start:start + n]
            if all(s & m == k for s, m, k in zip(seg, pm, key)):
                # confirm both sides mask identically (LUI pairing intact)
                if masked(seg) == tuple(key):
                    hits.append(start)
        return hits


def derive_symbols(us_words, us_addr, us_gp, rg_words, rg_addr, rg_gp, symbols):
    """Map each US linker symbol to the regional value at the same references."""
    us_refs = references(us_words, us_addr, us_gp)
    rg_refs = dict(references(rg_words, rg_addr, rg_gp))
    out, problems, unreferenced = {}, [], []
    for name, value in symbols.items():
        if name == "_gp":
            out[name] = f"0x{rg_gp:08X}"
            continue
        v = int(value, 16)
        exact = [(i, val) for i, val in us_refs if val == v]
        near = exact or sorted(((i, val) for i, val in us_refs if 0 < val - v < 0x800),
                               key=lambda r: r[1] - v)[:1]
        if not near:
            unreferenced.append(name)
            continue
        values = {(rg_refs.get(i, None), val) for i, val in near}
        regional = {None if r is None else (r - (val - v)) & 0xFFFFFFFF for r, val in values}
        if len(regional) != 1 or None in regional:
            problems.append(name)
            continue
        out[name] = f"0x{regional.pop():08X}"
    # A symbol this routine never references cannot change its bytes; give it
    # the shift of the nearest referenced symbol so the link stays well formed.
    for name in unreferenced:
        v = int(symbols[name], 16)
        known = [(abs(int(symbols[k], 16) - v), int(out[k], 16) - int(symbols[k], 16))
                 for k in out if k != "_gp"]
        shift = min(known)[1] if known else 0
        out[name] = f"0x{(v + shift) & 0xFFFFFFFF:08X}"
    return out, problems
