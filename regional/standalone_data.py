"""PAL standalone data owners. No addresses are read out of the table being rebuilt."""

import hashlib
import json
from pathlib import Path
import struct

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
TITLE = "BIN/TITLE.OVL"
MOVIE = "BIN/MOVIE.OVL"
MENU = "BIN/MENU.OVL"

# Offsets from PAL .data. Exclude the card icons, a 32-byte gap and BSS.
TITLE_OBJECTS = (
    ("card_errors_pointer", 0, 4), ("mp_model_filenames", 4, 112),
    ("mp_setup_globals", 0x74, 24), ("movies", 0x8C, 244),
    ("filename_array", 0x180, 60), ("filename_letter_pointers", 0x5BC, 32),
    ("query_namer_state", 0x5DC, 220), ("modes", 0x6B8, 480),
    ("mp_score_time_ptrs", 0x8B8, 8), ("mp_main_entries", 0x8C0, 36),
    ("mp_volume_ptrs", 0x8E4, 12), ("mp_options_entries", 0x8F0, 84),
    ("mp_handicap_ptrs", 0x944, 8), ("mp_player_entries", 0x94C, 144),
    ("mp_controller_entries", 0x9DC, 216), ("controller_assignments", 0xAB4, 16),
    ("mp_mode", 0xAC4, 36), ("mp_modes", 0xAE8, 192), ("cheat_keys", 0xBA8, 48),
)

# Callback boundaries also used before PAL code recovery. Each is bounded by
# two JR RA instructions and their delay slots. Recovered owners must agree
# with these addresses. The fallback itself grants no instruction credit.
CALLBACKS = {
    "iExecuteIntro": (0x48A8, 0x49FC), "iSetupMp": (0x58E0, 0x5CBC),
    "iSetupTally": (0x5CBC, 0x6248), "iExecuteMpControl": (0x9598, 0x95A0),
    "iModifyMpOptions": (0x9AE4, 0x9C80), "iSetupMpMain": (0x9E94, 0x9F58),
    "iSetupMpOptions": (0x9F58, 0xA03C), "iSetupMpPlayer": (0xA03C, 0xA084),
    "iInitializeMpPlayer": (0xA348, 0xA468), "iLeaveMpOptions": (0xA608, 0xA610),
}


def load(path):
    return json.loads(path.read_text(encoding="utf-8"))


def layouts(file, end):
    if file == MENU:
        return [(0, 4)]
    if file == MOVIE:
        return [(0, 4), (end, 84), (end + 84, 8)]
    if file == TITLE and end == 0xAC80:
        return [(0, 4)] + [(end + start, size) for _, start, size in TITLE_OBJECTS]
    raise ValueError(f"Unsupported standalone layout: {file}")


def classify(file, data, payload):
    """Replace the provisional anchors with whole, non-overlapping PAL objects."""
    if file in (TITLE, MOVIE) and "confirmed_data" not in payload:
        raise ValueError(f"{file}: missing PAL .data anchor")
    code = payload["code"]
    end = code["start"] + code["size"]
    if file == TITLE:
        if payload["confirmed_data"]["size"] != 64 or len(data) != 0xCF38 or any(data[0xB858:]):
            raise ValueError("Invalid PAL TITLE data anchor or BSS")
        for start, stop in CALLBACKS.values():
            if any(struct.unpack_from("<I", data, off - 8)[0] != 0x03E00008 for off in (start, stop)):
                raise ValueError("Invalid PAL TITLE callback boundary")
        # iSetupMpPlayer computes ((player * 3) * 8 + player) * 2.
        if struct.unpack_from("<5I", data, 0xA040) != (
                0x00041040, 0x00441021, 0x000210C0, 0x00441021, 0x00021040):
            raise ValueError("PAL handicap string stride changed")
    elif file == MOVIE and (payload["confirmed_data"]["size"] != 4160
                            or payload["confirmed_data"]["vs_us"] != "identical"):
        raise ValueError("Invalid PAL MOVIE .data anchor")

    def span(start, size):
        return {"start": start, "size": size,
                "sha256": hashlib.sha256(data[start:start + size]).hexdigest()}

    reviewed = [span(start, size) for start, size in layouts(file, end)]
    result = {"size": len(data), "code": code, "initialized_objects": reviewed}
    if file == MOVIE:
        result["confirmed_data"] = span(end + 92, 4160 - 92)
    return result


def ranges(file, payload):
    code = payload["code"]
    end = code["start"] + code["size"]
    expected = layouts(file, end)
    spans = payload["initialized_objects"]
    if (code["start"] < 8 or end > payload["size"]
            or [(s["start"], s["size"]) for s in spans] != expected):
        raise ValueError(f"{file}: incomplete standalone data ownership")
    tail = payload.get("confirmed_data")
    if ((file == MOVIE and (not tail or (tail["start"], tail["size"]) != (end + 92, 4068)))
            or (file != MOVIE and tail)):
        raise ValueError(f"{file}: invalid remaining standalone target")
    return spans


def expand(build, inventory, objects):
    manifest = load(HERE / (build["version"] + ".json"))
    files = {}
    for file in (MENU, MOVIE, TITLE):
        group = inventory["standalone"][file]
        digest = group["builds"][build["version"]]
        payload = group["payloads"][digest]
        functions = [r for r in manifest["functions"] if r.get("target_file") == file]
        bases = {int(r["address"], 16) - int(r["target_file_offset"], 16) for r in functions}
        if len(bases) != 1 or any(r["target_file_sha256"] != digest for r in functions):
            raise ValueError(f"{file}: inconsistent regional load base or payload")
        files[file] = bases.pop(), digest, ranges(file, payload), functions

    title, _, _, functions = files[TITLE]
    labels = {k: int(v, 16) for r in functions for k, v in r["linker_symbols"].items()}
    us = load(ROOT / "config/overlay_functions.json")["functions"]
    owners = {0x8014B950 + int(r["target_file_offset"], 16): r["name"]
              for r in us if r["target_file"] == TITLE}
    code = {r["name"]: int(r["address"], 16) for r in functions}

    def resolve(name, old):
        address = int(old, 16)
        if name in CALLBACKS:
            fallback = title + CALLBACKS[name][0]
            if code.get(owners[address], fallback) != fallback:
                raise ValueError(f"Callback disagrees with PAL function: {name}")
            return fallback
        if address in owners:
            return code[owners[address]]
        if name == "SysStopMovie":
            return labels[name]
        if name == "mMpArenaNamesSource":
            return files[MOVIE][0] - 0x9B20
        if name.startswith("mMpModelFile_"):
            return title + address - 0x8014B950
        if name == "mFileList":
            return labels["D_80157118"]
        # Retained TITLE data after the extra PAL movie descriptor and pointer.
        if 0x80156AF8 <= address < 0x80157114:
            return labels["mModes"] + address - 0x80156BF4
        # BSS has different shifts before and after the enlarged handicap buffers.
        if 0x801582D8 <= address <= 0x80158498:
            return labels["mFilenameLetters"] + address - 0x801582D8
        if 0x80158570 <= address <= 0x80158810:
            return labels["mStrings"] + address - 0x80158670
        raise ValueError(f"Unbound PAL data symbol: {name}")

    rows = []
    for file, (base, digest, spans, _) in files.items():
        identity, = [r for r in objects["objects"] if r["file"] == file and r["file_offset"] == "0x0"]
        templates = [identity]
        if file == MOVIE:
            templates += [load(ROOT / "config/movie_data_globals.json"),
                          dict(name="movieFrameLimits", source_path="src/data/overlay/movie_frame_limits.c",
                               size=8, offsets={"movieLastFrame": 0, "movieCurrentFrame": 4})]
        if file == TITLE:
            templates += [load(ROOT / f"config/title_{stem}_data.json") for stem, _, _ in TITLE_OBJECTS]
        for template, span in zip(templates, spans, strict=True):
            name, source = template["name"], template["source_path"]
            start, size = span["start"], span["size"]
            address = base + start
            if name == "mTitleModeMovies":
                offsets = {"mTitleModeMovies": 0, "mStartupMovies": 216,
                           "mTitleScreenMovie": 236, "mTitleDemoMovies": 240}
                source = "src/data/overlay/pal_title_movies.c"
            elif size != template["size"]:
                raise ValueError(f"{name}: standalone object size changed")
            elif "offsets" in template:
                offsets = template["offsets"]
            else:
                old = template.get("link_address", template.get("address"))
                offsets = {n: int(v, 16) - int(old, 16)
                           for n, v in template.get("symbols", {name: old}).items()}
                if name == "mMpPlayerHandicapPtr":
                    source = "src/data/overlay/pal_title_handicap.c"
            ext = template.get("external_symbols", template.get("external_bss_symbols",
                                                                 template.get("linker_symbols", {})))
            symbols = {n: hex(address + off) for n, off in offsets.items()}
            # The code alias for mMpPlayerEntries points at entry 3's setting.
            check = {n: int(v, 16) + (40 if n == "mMpPlayerEntries" else 0)
                     for n, v in symbols.items() if n in labels and file == TITLE}
            if (0 not in offsets.values() or any(not 0 <= off < size for off in offsets.values())
                    or any(labels[n] != v for n, v in check.items())):
                raise ValueError(f"{name}: invalid standalone data label")
            rows.append(dict(name=name, source_path=source, section="data", size=size,
                             address=hex(address), symbols=symbols, target_file=file,
                             external_symbols={k: hex(resolve(k, v)) for k, v in ext.items()},
                             target_file_offset=hex(start), target_file_sha256=digest,
                             target_sha256=span["sha256"]))
    return rows


def verify_retail(build, inventory, files):
    """Check regional linker bases against actual callers, strings and storage."""
    objects = load(ROOT / "config/overlay_data_objects.json")
    rows = {r["name"]: r for r in expand(build, inventory, objects)}
    title = files[TITLE]
    base = int(rows["mCardErrors"]["address"], 16) - 0xAC80
    for name, value in rows["mMpModelFilenames"]["external_symbols"].items():
        start = int(value, 16) - base
        expected = name.removeprefix("mMpModelFile_").encode("ascii") + b"\0"
        if not 8 <= start < 0x7A8 or title[start:start + len(expected)] != expected:
            raise ValueError(f"{name}: PAL model filename differs")
    handicap = rows["mMpPlayerHandicapPtr"]["external_symbols"]["mMpPlayerHandicapString"]
    hi, lo = struct.unpack_from("<II", title, 0xA054)
    if (hi >> 16 != 0x3C04 or lo >> 16 != 0x2484
            or ((hi & 0xFFFF) << 16) + struct.unpack_from("<h", title, 0xA058)[0] != int(handicap, 16)):
        raise ValueError("PAL handicap storage reference differs")
    if (struct.unpack_from("<15I", title, 0xAE00) != tuple(base + 0xB858 + i * 40 for i in range(15))
            or any(title[0xB858:])):
        raise ValueError("PAL directory pointers or storage differ")
    movie = files[MOVIE]
    frame = rows["movieFrameLimits"]
    # The PAL-G .rdata prefix is four bytes longer than in the other releases.
    delta = int(frame["target_file_offset"], 16) - 0x45D0
    for pc, op, offset in ((0x688, 35, 4), (0x690, 35, 0), (0x7D8, 43, 0), (0x848, 43, 4)):
        pc += delta
        instruction, = struct.unpack_from("<I", movie, pc)
        address = int(frame["address"], 16) + offset
        reg = (instruction >> 21) & 31
        upper = 0x3C000000 | (reg << 16) | ((address + 0x8000) >> 16)
        if (instruction >> 26 != op or (instruction & 0xFFFF) != address & 0xFFFF
                or upper not in struct.unpack_from("<6I", movie, pc - 24)):
            raise ValueError("PAL movie frame limit reference differs")
