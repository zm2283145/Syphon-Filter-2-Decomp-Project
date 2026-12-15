"""Resident demo playback, input and message-consumer storage."""
import struct

import combined as c
from dispatch_banks import _relocations
from mission_storage import Access, verify_accesses


def verify_small_data(source, images, base, runtime):
    """Check every access to the three small-data owners, including the writes."""
    for name, symbol, size, sites in (
            ("iSysDisplayWindows", "sf_sys_demo_string_8011F52C", 4, {
                0x1A9D0: 0xAF8408C8, 0x1AA04: 0x8F8408C8, 0x1AA18: 0xAF8208C8,
                0x1AA28: 0x8F8408C8, 0x1AA34: 0xAF8208C8, 0x1AAB0: 0x8F8408C8}),
            ("iSysDisplayWindows", "sf_sys_demo_blink_8011F530", 1, {
                0x1A9F4: 0x938208CC, 0x1AA0C: 0xA38008CC, 0x1AAE0: 0xA38208CC}),
            ("SysInit", "D_8011F538", 4, {0x1AE30: 0x278208D4, 0x1AE40: 0xAF8208D4})):
        unit = source[name]
        addr = runtime.definitions[symbol]
        if (unit.references.get(symbol) != addr or runtime.parts[".bss." + symbol] != (addr, size, None)
                or len(images) != 2 or any(
                    c.GP + (word & 0xffff) != addr or any(struct.unpack_from("<I", image, off)[0] != word
                                                           for image in images)
                    for off, word in sites.items())):
            raise ValueError(f"Unexpected MAIN storage for {symbol}")
        start = unit.parts[".text"][0] - base
        actual = {start + pos: kind for pos, (kind, sym) in _relocations(unit, ".text").items()
                  if sym == symbol}
        if actual != {pos: 7 for pos in sites}:
            raise ValueError(f"Missing MAIN GP relocation to {symbol}")


def verify(units, runtime, images, base):
    source = {u.name: u for u in units}
    verify_small_data(source, images, base, runtime)
    sprites = "sf_sys_demo_sprites_80127958"
    frame = "sf_func_8002A7E0"
    fields = {name: (runtime.definitions[name] - base, width)
              for name, width in (("demoData", 4), (sprites, 80), ("D_8011F630", 4), ("D_8012A020", 2804))}
    fields["D_8011F69C"] = fields["demoData"]
    fields["D_80129520"] = (runtime.definitions["sysMsgQueue"] - base, 2804)
    table = source["MainDataSysTables"]
    fields["D_8010F340"] = (table.definitions["D_8010F340"] - base, 4)
    if (base != 0x8000F800 or table.definitions["D_8010F340"] != table.definitions["sysTable"] + 4
            or _relocations(table, ".data").get(16) != (2, "SysScriptEvent")
            or any(runtime.parts[".bss." + name] != (pos + base, width, None)
                   for name, (pos, width) in fields.items() if name not in (
                       "D_8011F69C", "D_80129520", "D_8010F340"))):
        raise ValueError("Inconsistent MAIN frame storage")
    verify_accesses("MAIN", images, base, units, fields, (
        Access("JoystickProcess", "demoData", 0x4012C, (0x3C028012, 0x8C42F69C)),
        Access("JoystickProcess", "demoData", 0x40160, (0x3C038012, 0x8C63F69C)),
        Access("JoystickProcess", "demoData", 0x401C8, (0x3C018012, 0xAC20F69C)),
        Access("MainLoop", "D_8011F69C", 0x1A484, (0x3C018012, 0xAC20F69C)),
        Access("MainLoop", "D_8011F69C", 0x1A4BC, (0x3C018012, 0xAC22F69C)),
        Access("MainLoop", "D_8011F69C", 0x1A4D0, (0x3C058012, 0x24A5F69C)),
        Access("MainLoop", "D_8011F630", 0x19F40, (0x3C018012, 0xAC20F630)),
        Access("iSysDisplayWindows", sprites, 0x1A998, (0x3C108012, 0x26107958)),
        Access(frame, "D_80129520", 0x1B1C4, (0x3C048012, 0x24846358)),
        Access(frame, "D_8012A020", 0x1B1CC, (0x3C108012, 0x26106E58)),
        Access(frame, "D_8010F340", 0x1B220, (0x3C018011, 0x8C22C620), 8)))
    for caller, off, symbol, callee in (
            ("iSysDisplayWindows", 0x1A9A8, "TextSpriteInitialize", "TextSpriteInitialize"),
            (frame, 0x1B1D4, "func_8002B924", "SysCopyMsgQueue"),
            ("SysCopyMsgQueue", 0x1B864, "EGSMiscMemcpy", "EGSMiscMemcpy")):
        user = source[caller]
        target = source[callee].parts[".text"][0]
        if (user.references.get(symbol) != target
                or _relocations(user, ".text").get(base + off - user.parts[".text"][0]) != (4, symbol)
                or any(struct.unpack_from("<I", image, off)[0] != 0x0C000000 | (target >> 2 & 0x3FFFFFF)
                       for image in images)):
            raise ValueError(f"Unexpected frame call to {callee}")
    # Five 16-byte glyphs. The 100 slots can each be copied once since
    # SysCopyMsgQueue clears the type after copying its seven words.
    for pos, words in (
            (0x1A9A8, (0x0C0296BF, 0x24050005)),
            (0x96314, (0x24840006, 0xA0860009, 0xA080FFFE, 0xA080FFFF, 0xA0800000,
                       0x24840010, 0xAC600000, 0x2442FFFF, 0x1445FFF8, 0x24630010)),
            (0x1B4DC, (0x3C038012, 0x24636358, 0x8C640000, 0, 0x28820064, 0x1040009F,
                       0x000410C0, 0x00441023, 0x00021080, 0x24630004)),
            (0x1B854, (0x03D12021, 0x2631001C, 0x26940001, 0x02F32821,
                       0x0C0041D4, 0x24060007, 0xA6000004, 0x2673001C)),
            (0x1B894, (0xAEE00000, 0xAFD40000)),
            (0x1B1D8, (0x02002821, 0x8E120000)),
            (0x1B214, (0x00021840, 0x00621821, 0x00031880, 0x3C018011, 0x00230821, 0x8C22C620))):
        if any(struct.unpack_from(f"<{len(words)}I", image, pos) != words for image in images):
            raise ValueError(f"Invalid MAIN frame layout at {pos:#x}")
