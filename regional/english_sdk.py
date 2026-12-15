"""PsyQ 4.4 placements shared by the English revisions. All library inputs stay local."""

from hashlib import sha256

import movie_sdk
import psyq_lib
from sdk_private import relocate

MOVIE_BASE = 0x80142384
# MOVIE loses four bytes before the library portion. All retained exports,
# section-relative targets and callback entries have the same file bias.
BIAS = -4


def private_main(row, modules, image, addresses):
    """Rebuild the private CDREAD prefix and complete PADIF object."""
    cd = row["module"] == "CDREAD"
    obj = modules[row["library"], row["module"]]
    names = dict(addresses, CD_cbread=0x8011CF6C, CD_read_dma_mode=0x8011CF70)
    # PAL's pad function-pointer table starts 0xE4 later than US.
    if not cd:
        for owner in movie_sdk.load("config/main_data_objects.json")["objects"]:
            for name, address in owner["symbols"].items():
                if name in obj.xrefs.values() and 0x8011D13C <= int(address, 16) <= 0x8011D194:
                    names[name] = int(address, 16) + 0xE4
    start = int(row["address"], 16)
    # CDREAD uses .data+0/8/12/32/40 and three .rdata format strings.
    # PADIF's five callback pointers start at .data+16.
    layout = ({".text": 0x800F71D0, ".data": 0x8011D02C, ".rdata": 0x8010BC00}
              if cd else {".text": 0x80106C98, ".data": 0x8011E3F8})
    if (start, row["size"]) != (layout[".text"], 1376 if cd else 1584):
        raise ValueError("Unexpected English private SDK extent")
    bases = {sid: layout[s.name] for sid, s in obj.sections.items() if s.name in layout}
    symbols = {k: names[v] for k, v in obj.xrefs.items() if v in names}
    code = None
    for sid, address in bases.items():
        section = obj.sections[sid]
        is_code = section.name == ".text"
        size = row["size"] if is_code else len(section.data)
        patches = [p for p in section.patches if p[0] < size]
        if is_code and len(patches) != (102 if cd else 115):
            raise ValueError("Unexpected private SDK relocation count")
        blob = relocate(section.data[:size], patches, bases, symbols)
        offset = address - 0x80010000 + 0x800
        if len(blob) != size or blob != image[offset:offset + size]:
            raise ValueError(f"{row['module']} {section.name} differs from retail")
        if is_code:
            code = blob
    return code


def movie_link(modules, addresses, payload):
    """Apply the reviewed US library boundaries at English file offsets."""
    names = dict(addresses)
    rows = movie_sdk.load(movie_sdk.MANIFEST)["functions"]
    names.update({r["symbol"]: MOVIE_BASE + int(r["offset"], 16) + BIAS for r in rows})
    names.update({name: MOVIE_BASE + span[0] + BIAS for name, span in movie_sdk.C_EXTENTS.items()})

    def text_address(module, offset):
        return movie_sdk.text_address(module, offset) - movie_sdk.BASE + MOVIE_BASE + BIAS

    linked = {}
    for archive, module, pos, lo, hi, exports in movie_sdk.RANGES:
        obj = modules[archive, module]
        text, = (s for s in obj.sections.values() if s.name == ".text")
        bases = {s.id: MOVIE_BASE + BIAS + movie_sdk.SECTIONS[module][s.name]
                 for s in obj.sections.values() if s.name in movie_sdk.SECTIONS.get(module, {})}
        symbols = {i: names[name] for i, name in obj.xrefs.items() if name in names}
        for i, (name, section, offset) in obj.xdefs.items():
            if section == text.id and name in names:
                symbols[i] = text_address(module, offset)
                if symbols[i] != names[name]:
                    raise ValueError(f"Inconsistent MOVIE symbol {name}")
        patches = []
        for offset, kind, expr in text.patches:
            if not lo <= offset < hi:
                continue
            if expr == ("secbase", text.id):
                expr = ("const", text_address(module, 0))
            elif expr[0] == ("op", 44) and expr[2] == ("secbase", text.id) and expr[1][0] == "const":
                expr = ("const", text_address(module, expr[1][1]))
            patches.append((offset - lo, kind, expr))
        result = relocate(text.data[lo:hi], patches, bases, symbols)
        start = pos + BIAS
        if result != payload[start:start + hi - lo]:
            raise ValueError(f"MOVIE {module} differs at {start:#x}")
        cursor = 0
        for name in exports.split():
            row, = (r for r in rows if r["symbol"] == name)
            if int(row["offset"], 16) != pos + cursor:
                raise ValueError(f"Incorrect MOVIE export offset for {name}")
            linked[name] = result[cursor:cursor + row["size"]]
            cursor += row["size"]
        if cursor != hi - lo:
            raise ValueError(f"Incomplete MOVIE library range at {pos:#x}")
    return linked


def load_modules(lib):
    archives = movie_sdk.load(movie_sdk.MANIFEST)["archives"]
    modules = {}
    for name in (*archives, "LIBPAD.LIB", "LIBCD.LIB"):
        data = (lib / name).read_bytes()
        if name in archives and sha256(data).hexdigest() != archives[name]:
            raise ValueError(f"Unexpected MOVIE library {name}")
        for module in psyq_lib.parse_lib(data):
            modules[name, module.name] = module.obj
    return modules
