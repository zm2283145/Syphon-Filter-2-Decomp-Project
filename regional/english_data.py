"""Compile the complete MOVIE data object and project only its unowned tail."""

import json

from bootstrap_matching import ROOT
from match_shared import sha
from match_overlay_data import assemble_object, link_object
import english_sdk
import mission_data
import mission_matches

FILE = "BIN/MOVIE.OVL"
SOURCE = "src/data/overlay/movie_data_045D4.c"
OUTPUT = ROOT / "local/build/english-movie-data"


def layout(build, inventory):
    _, _, _, base, bias = english_sdk.shifts(build)
    group = inventory["standalone"][FILE]
    digest = group["builds"][build["version"]]
    payload = group["payloads"][digest]
    tail = payload["confirmed_data"]
    frames = payload["initialized_objects"][-1]
    if ((frames["start"], frames["size"], tail["start"], tail["size"])
            != (0x45D4 + bias, 8, 0x45DC + bias, 4068)):
        raise ValueError("Unexpected MOVIE frame limits or tail")
    objects = mission_matches.load(ROOT / "config/overlay_data_objects.json")
    original, = (x for x in objects["objects"] if x["source_path"] == SOURCE)
    if (original["file"] != FILE or original["size"] != 4076 or original["external_symbols"]
            or original["section"] != "data" or int(original["file_offset"], 16) != 0x45D4):
        raise ValueError("Unexpected MOVIE data owner")
    address = base + frames["start"]
    delta = address - int(original["address"], 16)
    owner = dict(original, address=hex(address), file_offset=hex(frames["start"]),
                 symbols={k: hex(int(v, 16) + delta) for k, v in original["symbols"].items()})
    row = dict(name="MovieSdkData", source_path=SOURCE, target_file=FILE,
               target_file_sha256=digest, target_file_offset=hex(tail["start"]),
               size=tail["size"], target_sha256=tail["sha256"], section="data")
    return owner, frames, row


def binding(build, inventory):
    owner, frames, row = layout(build, inventory)
    return {"version": build["version"], "layout": mission_matches.digest([owner, frames, row]),
            "source": sha((ROOT / SOURCE).read_bytes().replace(b"\r\n", b"\n")),
            "projection": sha((ROOT / "regional/english_data.py").read_bytes().replace(b"\r\n", b"\n"))}


def verify(build, inventory, retail):
    owner, frames, row = layout(build, inventory)
    out = OUTPUT / build["version"]
    out.mkdir(parents=True, exist_ok=True)
    assembly, obj = assemble_object(owner, out)
    data = link_object(owner, out, assembly, obj)[owner["name"]]
    if sha(data) != owner["target_sha256"] or sha(data[:8]) != frames["sha256"]:
        raise ValueError("MOVIE data or shared frame limits differ")
    files = None
    if retail:
        files = {FILE: (ROOT / build["default_input"] / FILE).read_bytes()}
        if files[FILE][frames["start"]:frames["start"] + len(data)] != data:
            raise ValueError("PAL MOVIE data differs from the linked object")
    mission_data.check(row, data[8:], out, files)
    if retail and mission_matches.compare(out, [row]) != mission_matches.expected([row]):
        raise ValueError("Incorrect MOVIE data report")
    path = out / ("retail.json" if retail else "verified.json")
    path.write_text(json.dumps(binding(build, inventory), indent=2) + "\n", encoding="utf-8")
    print(f"{build['version']}: verified {row['size']} additional MOVIE data bytes")


def accepted(build, inventory, retail):
    folder = OUTPUT / build["version"]
    paths = ["retail.json"] if retail else ["verified.json", "retail.json"]
    if not any((folder / p).exists() and mission_matches.load(folder / p) == binding(build, inventory)
               for p in paths):
        raise ValueError("Run regional/verify.py to verify PAL MOVIE data")
    units = mission_matches.expected([layout(build, inventory)[2]])
    if retail and mission_matches.load(folder / "report.json")["units"] != units:
        raise ValueError("Stale MOVIE data report")
    return units[0]
