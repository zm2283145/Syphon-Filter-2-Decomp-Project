"""Non-relocated PsyQ 4.5 metadata preceding three exported routines."""
from hashlib import sha256
from pathlib import Path
import os

from psyq_lib import parse_lib


# FoxdieTeam/psyq_sdk c2ef6aec5823c6ca3a2ceef4ee370495e92fa4d2, psyq_4.5/lib
TAGS = (
    (0x80100F78, "LIBC.LIB", "A63", "puts",
     "456a7aa16e6f686ac4efb39531522cc9f99e323bc5ba9ff2e6f5a4d903c2eba2",
     "78158a20c3c5d9d0c59d63f044fe043c552b974d1cd9f7f4d86d2039e14feca0"),
    (0x80101278, "LIBAPI.LIB", "C114", "_96_remove",
     "efc557a4cc234fe07f01798f61a2511f556614a1ea56039b4fa225b46c8df33d",
     "ba6895de8d2cd7bb4a55485aa1d7f7a75af84046597371e928d5864f23051421"),
    (0x80106A64, "LIBGTE.LIB", "MSC00", "InitGeom",
     "2bfe86a7170d832c75403406b394ac0a75fd0ecf19e0e0d70b1e0b2e68ae1300",
     "66afad3cf899e5fa76eb7c37530762b33788e8759d7baab1e5e3540e627c490c"),
)


def tagged_modules(functions):
    """Yield original module inputs before either link path applies relocations."""
    root = Path(os.environ.get("SF_PSYQ45_LIB", "local/inputs/psyq45/LIB"))
    for address, library, module, symbol, file_hash, tag_hash in TAGS:
        raw = (root / library).read_bytes()
        if sha256(raw).hexdigest() != file_hash:
            raise ValueError(f"Wrong PsyQ 4.5 library: {library}")
        obj, = [m.obj for m in parse_lib(raw) if m.name == module]
        (name, sid, offset), = obj.xdefs.values()
        section = obj.sections[sid]
        prefix = bytes(section.data[:8])
        row, = [r for r in functions if int(r["address"], 16) == address + 8]
        if (name != symbol or offset != 8 or section.name != ".text"
                or (row["library"], row["module"], row["symbol"]) != (library, module, symbol)
                or len(section.data) != 8 + row["size"] or any(o < 8 for o, _, _ in section.patches)
                or sha256(prefix).hexdigest() != tag_hash):
            raise ValueError(f"Unexpected SDK prefix or export: {module}")
        routine = (bytes(section.data[8:]), [(o - 8, t, e) for o, t, e in section.patches],
                   obj.xrefs, obj.xdefs)
        yield address, row, obj, prefix, routine


def verify_tags(image, functions):
    from match_sdk import link
    addresses = {r["symbol"]: int(r["address"], 16) for r in functions}
    result = {}
    for address, row, obj, prefix, routine in tagged_modules(functions):
        body = link(row, routine, image, addresses)
        start = address - 0x80010000 + 0x800
        if (sha256(body).hexdigest() != row["target_sha256"]
                or prefix + body != image[start:start + len(prefix) + row["size"]]):
            raise ValueError(f"SDK module differs from retail: {row['module']}")
        result[address] = prefix
    return result
