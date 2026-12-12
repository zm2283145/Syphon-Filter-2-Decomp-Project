"""Link the private LIBPAD and LIBCD allocations from PsyQ objects."""

import json
import struct

from bootstrap_matching import ROOT
import psyq_lib


def validate_padif(row, rows):
    """A single module allocation, bounded by the independent library audit."""
    record = json.loads((ROOT / "config/library_placements.json").read_text(encoding="utf-8"))
    placed = [p for p in record["targets"]["MAIN"] if p["module"] == "LIBPAD.LIB:PADIF"]
    start = int(row["address"], 16)
    if (len(placed) != 1 or start != int(placed[0]["start"], 16)
            or start + row["size"] != int(placed[0]["end"], 16)
            or (row["library"], row["module"], row["symbol"]) != ("LIBPAD.LIB", "PADIF", ".text")):
        raise ValueError("Invalid PADIF allocation")
    wait = [(r["symbol"], int(r["address"], 16), r["size"]) for r in rows
            if r["library"] == "LIBPAD.LIB" and r["module"] == "WAITRC2"]
    if wait != [("setRC2wait", start - 192, 32), ("chkRC2wait", start - 160, 160)]:
        raise ValueError("PADIF requires the adjacent WAITRC2 exports")


def relocate(data, patches, bases, symbols):
    """Resolve only the relocation expressions actually used by these two modules."""
    def resolve(expr):
        op, arg = expr[:2]
        if op == "const":
            return arg
        if op == "secbase":
            return bases[arg]
        if op == "sym":
            return symbols[arg]
        if op == ("op", 44):
            return resolve(arg) + resolve(expr[2])
        raise ValueError("Unexpected SDK expression")

    result = bytearray(data)
    seen = set()
    for offset, kind, expr in patches:
        if offset in seen or offset % 4 or not 0 <= offset <= len(result) - 4:
            raise ValueError("Invalid SDK relocation location")
        seen.add(offset)
        value = resolve(expr)
        word, = struct.unpack_from("<I", result, offset)
        if kind == 0x10:
            word = value
        elif kind == 0x4A and not value & 3:
            word = (word & 0xFC000000) | ((value >> 2) & 0x03FFFFFF)
        elif kind in (0x52, 0x54):
            half = (value + 0x8000) >> 16 if kind == 0x52 else value
            word = (word & 0xFFFF0000) | (half & 0xFFFF)
        else:
            raise ValueError("Unsupported SDK relocation")
        struct.pack_into("<I", result, offset, word)
    return bytes(result)


def link_padif(row, lib_dir, image, addresses):
    obj, = [m.obj for m in psyq_lib.parse_lib((lib_dir / row["library"]).read_bytes())
            if m.name == row["module"]]
    text, = [i for i, s in obj.sections.items() if s.name == ".text"]
    data, = [i for i, s in obj.sections.items() if s.name == ".data"]
    if (list(obj.xdefs.values()) != [("padIntFunc", data, 16)] or obj.locals
            or len(obj.sections[text].patches) != 115 or len(obj.sections[data].patches) != 5):
        raise ValueError("Unexpected PADIF module or callback layout")
    manifest = json.loads((ROOT / "config/main_data_objects.json").read_text(encoding="utf-8"))
    names = dict(addresses)
    for owner in manifest["objects"]:
        names.update({name: int(value, 16) for name, value in owner["symbols"].items()})
    bases = {text: int(row["address"], 16), data: names["padIntFunc"] - 16}
    symbols = {key: names[name] for key, name in obj.xrefs.items()}
    linked = {}
    for index, size in ((data, 48), (text, row["size"])):
        linked[index] = relocate(obj.sections[index].data, obj.sections[index].patches, bases, symbols)
        start = bases[index] - 0x80010000 + 0x800
        if len(linked[index]) != size or linked[index] != image[start:start + size]:
            raise ValueError("PADIF section differs from retail")
    return linked[text]


def validate_cdread(row, rows):
    following = [(r["symbol"], int(r["address"], 16), r["size"]) for r in rows
                 if r["library"] == "LIBCD.LIB" and r["module"] == "CDREAD" and r is not row]
    if (row["library"] != "LIBCD.LIB" or row["module"] != "CDREAD"
            or row["symbol"] != ".text.prefix" or row["size"] != 1376
            or int(row["address"], 16) != 0x800F7008
            or following != [("CdRead", 0x800F7568, 412), ("CdReadSync", 0x800F7704, 260)]):
        raise ValueError("Invalid private CDREAD prefix")


def link_cdread(row, lib_dir, image, addresses):
    """Link all private text preceding the first export. CdReadBreak was omitted in retail."""
    modules = psyq_lib.parse_lib((lib_dir / row["library"]).read_bytes())
    obj, = [m.obj for m in modules if m.name == "CDREAD"]
    event, = [m.obj for m in modules if m.name == "EVENT"]
    sections = {s.name: i for i, s in obj.sections.items()}
    text = sections[".text"]
    code = obj.sections[text]
    exports = sorted((off, name) for name, index, off in obj.xdefs.values() if index == text)
    if exports[:2] != [(1376, "CdReadBreak"), (1792, "CdRead")]:
        raise ValueError("Unexpected CDREAD text boundaries")
    names = dict(addresses)
    for source in ("shared_functions", "sf2_functions"):
        manifest = json.loads((ROOT / f"config/{source}.json").read_text(encoding="utf-8"))
        for fn in manifest["functions"]:
            if fn.get("scope", "main_core") == "main_core":
                names[fn["name"]] = int(fn["address"], 16)
    objects = json.loads((ROOT / "config/main_data_objects.json").read_text(encoding="utf-8"))
    for owner in objects["objects"]:
        names.update({name: int(value, 16) for name, value in owner["symbols"].items()})
    bases = {text: int(row["address"], 16), sections[".rdata"]: names["D_8010BB3C"],
             sections[".data"]: names["D_8011CF48"]}
    data, = [i for i, s in event.sections.items() if s.name == ".data"]
    fields = {name: offset for name, index, offset in event.xdefs.values() if index == data}
    if fields != {"CD_cbread": 0, "CD_read_dma_mode": 4} or names["CD_read_dma_mode"] != names["CD_cbread"] + 4:
        raise ValueError("Unexpected EVENT data bindings")
    for section, address, size in ((event.sections[data], names["CD_cbread"], 16),
                                   (obj.sections[sections[".data"]], bases[sections[".data"]], 64),
                                   (obj.sections[sections[".rdata"]], bases[sections[".rdata"]], 80)):
        start = address - 0x80010000 + 0x800
        if section.patches or len(section.data) != size or image[start:start + size] != section.data:
            raise ValueError("CDREAD data differs from retail")
    size = row["size"]
    patches = [p for p in code.patches if p[0] < size]
    if len(patches) != 102:
        raise ValueError("Unexpected CDREAD relocation count")
    symbols = {key: names[name] for key, name in obj.xrefs.items() if name in names}
    linked = relocate(code.data[:size], patches, bases, symbols)
    start = bases[text] - 0x80010000 + 0x800
    if linked != image[start:start + size]:
        raise ValueError("CDREAD private text differs from retail")
    return linked
