"""ParticleUpdateGlass has a runtime transform slot between its body and return."""
from hashlib import sha256

OWNER = "ParticleUpdateGlass"
OBJECT = "ParticleTransformWorldToScreen"
ADDRESS = 0x80075FF4
SLOT = (0x80076044, 0x800760A4)
DIGEST = "24e4414dfd1c1fb9f6769ac250eaeb35a6a960c94be4928eb11d9819f519c794"


def project(unit, overlaps):
    if (unit["name"] != OWNER or unit["manifest"] != "sf2_functions"
            or unit["source_path"] != "src/asm/particle_update_glass.s"
            or unit["address"] != ADDRESS or unit["size"] != 192
            or unit["target_sha256"] != DIGEST or overlaps != [SLOT]):
        raise ValueError("Invalid particle storage owner or extent")
    unit["allocation_size"] = unit["size"]
    unit["size"] = unit["symbols"][0]["size"] = 96


def code_view(elf, allocation):
    symbols = [s for s in elf["symbols"] if s["name"] in (OWNER, OBJECT)]
    if len(symbols) != 2 or {s["name"] for s in symbols} != {OWNER, OBJECT}:
        raise ValueError("Missing or duplicate particle symbols")
    fn, obj = sorted(symbols, key=lambda s: s["value"])
    if ((fn["name"], fn["type"], fn["value"], fn["size"]) != (OWNER, 2, ADDRESS, 192)
            or (obj["type"], obj["value"], obj["size"]) != (1, SLOT[0], 96)
            or not 0 < fn["section"] == obj["section"] < len(elf["sections"])):
        raise ValueError("Invalid linked particle object")
    text = elf["sections"][fn["section"]]
    if (text["name"] != ".text" or text["address"] != ADDRESS or text["data"] != allocation
            or allocation[80:176] != bytes(96) or sha256(allocation).hexdigest() != DIGEST):
        raise ValueError("Particle allocation, jump or return path changed")
    return allocation[:80] + allocation[176:]
