"""Joint link of selected retail banks with independent load ranges."""
import struct
import subprocess

import combined as c
import bnr_banks


BANKS = ("TITLE", "AIRBASEX", "ARENA1", "COLO", "DISCO", "GARAGE", "SLUMS", "SLUMS2", "TRAIN",
         "AIRBASE", "HWAY", "BRIDGE", "TRAIN2", "WRECK", "DARKMUSE", "CHINBOSS", "MOSCOW",
         "MOSCOW2", "MOSCOW3", "GULAG", "GULAG2", "LABS1", "LABS2")
WINDOWS = (*BANKS, "MENU", "MOVIE")


def load_address(tag, address, size, *, windows=None):
    """MENU and MOVIE share the texture cache but have different file bytes."""
    images = (*bnr_banks.IMAGES, "BNR/OBJ_EFX.BNR") if windows else bnr_banks.IMAGES
    if tag in images:
        base = bnr_banks.BASE
        if not base <= address < address + size <= base + 0x10000:
            raise ValueError(f"Section outside {tag}")
        return 0x91000000 + images.index(tag) * 0x10000 + address - base
    cache, title, init = windows if windows is not None else (0x80142150, 0x8014B950, 0x80158878)
    start, stop = (cache, title) if tag in ("MENU", "MOVIE") else (title, init)
    if tag not in WINDOWS or not start <= address < address + size <= stop:
        raise ValueError(f"Section outside {tag}")
    return 0x90000000 + WINDOWS.index(tag) * 0x10000 + address - start


def align_input(path, keys):
    """LLD OVERLAY has no SUBALIGN. Apply SUBALIGN(1) to scratch sections only."""
    elf = c.read_elf(path)
    if elf["type"] != 1:
        raise ValueError("Expected relocatable input")
    data = bytearray(path.read_bytes())
    start, = struct.unpack_from("<I", data, 32)
    step, = struct.unpack_from("<H", data, 46)
    for index, section in enumerate(elf["sections"]):
        if section["name"] in keys:
            struct.pack_into("<I", data, start + step * index + 32, 1)
    path.write_bytes(data)


def empty_sections(lines):
    # Empty orphan sections can align the previous segment past the next VMA.
    for section in (".text", ".data", ".rodata", ".bss"):
        lines.append(f".remaining{section} : SUBALIGN(1) {{ *({section} .remaining{section}) }}")
        lines.append(f'ASSERT(SIZEOF(.remaining{section}) == 0, "Unexpected {section} input")')


def link(directory, units, aliases, label, tags, *, windows=None, gp=c.GP, expressions=c.LOAD_EXPRESSIONS):
    """Keep all real VMAs. Give each overlay a separate LMA interval for its file bytes."""
    if len({u.name for u in units}) != len(units) or len({u.path for u in units}) != len(units):
        raise ValueError("Ambiguous joint object")
    groups = {}
    for u in units:
        tag = tags[u.name]
        if tag not in (*WINDOWS, *bnr_banks.MODULES, "MAIN", "INIT") or u.path.parent != directory:
            raise ValueError("Unexpected bank or nonlocal object")
        groups.setdefault(tag, []).append(u)
    for bank, group in groups.items():
        if c.layout_overlaps(group):
            raise ValueError(f"{bank}: overlapping retail allocations")
    lines = [f"_gp = {gp:#x};", "ENTRY(__SN_ENTRY_POINT)", "SECTIONS {",
             ".sn_ctors : { KEEP(*(.ctors .ctors.*)) }",
             'ASSERT(SIZEOF(.sn_ctors) == 0, "Unexpected startup constructors")']
    used = {s for u in units for s in u.references}
    lines.extend(f"{s} = {name};" for s, name in sorted(aliases.items()) if s in used)
    expected = {}
    for u in units:
        if tags[u.name] in (*WINDOWS, *bnr_banks.MODULES):
            align_input(u.path, u.parts)
    spans = [(part[0], k, u.name, u) for u in units for k, part in u.parts.items()]
    order = (lambda span: (tags[span[2]], span[0])) if windows else None
    previous = None
    for address, key, name, u in sorted(spans, key=order):
        section = f"{key}.{u.path.stem}"
        expected[section] = (name, u.parts[key])
        tag = tags[name]
        origin = "." if windows and previous == (tag, address) else hex(address)
        previous = tag, address + u.parts[key][1]
        if tag in (*WINDOWS, *bnr_banks.MODULES):
            load = load_address(tag, address, u.parts[key][1], windows=windows)
            lines.append(f"OVERLAY {origin} : AT({load:#x}) {{ {section} {{ {u.path.name}({key}) }} }}")
        else:
            lines.append(f"{section} {origin} : AT({address:#x}) SUBALIGN(1) {{ {u.path.name}({key}) }}")
    for u in units:
        if u.name in ("runtime", "init_runtime"):
            for symbol, expr in expressions.items():
                if symbol in u.definitions:
                    lines.append(f"{symbol} = ABSOLUTE({expr});")
                    lines.append(f'ASSERT({symbol} == {u.definitions[symbol]:#x}, "Invalid {symbol}")')
    empty_sections(lines)
    lines.extend(["/DISCARD/ : { *(.got .reginfo .MIPS.abiflags .pdr .mdebug* .comment .gnu.attributes) }", "}"])
    (directory / f"{label}.ld").write_text("\n".join(lines) + "\n")
    cmd = [*c.LD, "-EL", "-T", f"{label}.ld", "-Map", f"{label}.map",
           "-o", f"{label}.elf", *[u.path.name for u in units]]
    with (directory / f"{label}.log").open("w") as log:
        status = subprocess.run(cmd, cwd=directory, stderr=log).returncode
    return status, expected
