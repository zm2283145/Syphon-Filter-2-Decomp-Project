"""Reviewed runtime storage inside BNR functions.

An exclusion affects byte accounting only. The compiler, linker and library
audit always see one complete allocation at its original file offset.
"""
import hashlib


RAIN = "BNR/OBJ_RAIN.BNR"
OWNER = "OBJ_RAIN_03D4"
OBJECT = "OBJ_RAIN_D_0458"
START, END = 0x458, 0x4B8
RAIN_CODE = ((0, START), (END, 0xF10))


def storage(overlay):
    """Only the identified, reviewed transform copy may be subtracted."""
    if overlay.get("file") != RAIN:
        if "code_exclusions" in overlay:
            raise ValueError("Unexpected mission code exclusion")
        return None
    rows = overlay.get("code_exclusions")
    if not isinstance(rows, list) or len(rows) != 1 or not isinstance(rows[0], dict):
        raise ValueError("Expected exactly one OBJ_RAIN storage object")
    row = rows[0]
    if (overlay["file_sha256"] != "2a3586b157116ae16fbabcf72b8289fe7de396751bfca670f5a1573906cc5a5c"
            or (int(overlay["code"]["start"], 16), int(overlay["code"]["end"], 16)) != (0, 0xF10)
            or row.get("start") != hex(START) or row.get("end") != f"0x{END:X}"
            or row.get("function") != OWNER or row.get("symbol") != OBJECT
            or row.get("sha256") != hashlib.sha256(bytes(END - START)).hexdigest()
            or not isinstance(row.get("evidence"), str) or not row["evidence"].strip()):
        raise ValueError("Invalid OBJ_RAIN storage evidence")
    return row


def function_storage(overlay, function):
    row = storage(overlay)
    start = int(function["target_file_offset"], 16)
    end = start + function["size"]
    if function["name"] == OWNER:
        if (not row or (start, end) != (0x3D4, 0xC18)
                or function["target_sha256"] != "b1b065885b7f0ec96c28d96564336d77fc135a66697f9d68d870058d5605bc31"
                or function.get("compiler_extra_flags") != ["-ffixed-$23"]
                or function.get("address") != "0x801803D4"
                or function.get("source_path") != "src/recovered/bnr_obj_rain_update.c"
                or function.get("compiler") != "gcc-2.7.2-psx"
                or not isinstance(function.get("unowned_alignment_pad"), dict)
                or function["unowned_alignment_pad"].get("bytes") != 12
                or function.get("linker_symbols", {}).get("_gp") != "0x80180000"
                or OBJECT in function["linker_symbols"]):
            raise ValueError("Invalid OBJ_RAIN storage owner")
        return row
    if row and start < END and START < end:
        raise ValueError("Another function overlaps OBJ_RAIN storage")
    return None


def verify_object(elf, allocation, *, section_name=".text"):
    """Check the nested STT_OBJECT in the original linked ELF, before projection."""
    symbols = elf["symbols"]
    owners = [s for s in symbols if s["name"] == OWNER]
    objects = [s for s in symbols if s["name"] == OBJECT]
    if len(owners) != 1 or len(objects) != 1:
        raise ValueError("Missing or duplicate OBJ_RAIN symbol")
    fn, obj = owners[0], objects[0]
    if (fn["type"] != 2 or fn["value"] != 0x801803D4 or fn["size"] != 2116
            or obj["section"] != fn["section"] or obj["type"] != 1
            or obj["value"] != 0x80180000 + START or obj["size"] != END - START
            or not 0 < fn["section"] < len(elf["sections"])
            or any(s not in (obj, fn) and s["type"] in (1, 2) and s["section"] == fn["section"]
                   for s in symbols)):
        raise ValueError("Invalid OBJ_RAIN inline object")
    text = elf["sections"][fn["section"]]
    # BGEZ $zero from two words before the reservation, with an empty delay slot.
    jump = START - 0x3D4 - 8
    if (text["name"] != section_name or text["address"] != fn["value"]
            or len(allocation) != fn["size"] or text["data"][:fn["size"]] != allocation
            or any(allocation[START - 0x3D4:END - 0x3D4])
            or int.from_bytes(allocation[jump:jump + 8], "little") != 0x04010000 + 1 + (END - START) // 4):
        raise ValueError("OBJ_RAIN storage must be zero and skipped by its branch")


def code_view(unit, payload):
    """Compact objdiff-only view. Never use this for relocation or matching."""
    if "storage" not in unit:
        return payload
    if (unit["file"] != RAIN or unit["name"] != OWNER or unit["file_offset"] != 0x3D4
            or unit["size"] != 2116 - (END - START)
            or len(payload) != unit["allocation_size"] or len(payload) != 2116
            or hashlib.sha256(payload).hexdigest() != unit["target_sha256"]
            or any(payload[START - 0x3D4:END - 0x3D4])):
        raise ValueError("Invalid OBJ_RAIN report allocation")
    return payload[:START - 0x3D4] + payload[END - 0x3D4:]
