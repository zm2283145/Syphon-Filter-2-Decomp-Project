"""Build tracked C once and link it at every regional build's addresses.

Objects depend only on the source body, compiler and assembler flags, so each
routine is compiled once and then linked per build. Exactness is decided per
build by the linked bytes (and, with --retail, by the build's own files).

  python regional/verify.py                  # ROM-free: all registry builds
  python regional/verify.py --retail         # also compare local game files
  python regional/verify.py --manifest local/regional/X.json --retail
"""

import argparse
import hashlib
import json
import os
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(HERE))

JOBS = int(os.environ.get("SF_REGIONAL_JOBS", "3"))


def sha(data):
    return hashlib.sha256(data).hexdigest()


def rel(path):
    return Path(path).resolve().relative_to(ROOT.resolve()).as_posix()


def compile_object(row):
    from match_shared import ASM_FLAGS, source_body, validate_asm_item
    if row["source_path"].endswith(".s"):
        # English PAL can relocate reviewed operands in the US assembly.
        if row.get("us_manifest") == "movie_sdk_asm":
            import movie_sdk
            owner, = movie_sdk.load(movie_sdk.ASM_MANIFEST)["functions"]
            validate_asm_item(owner, (ROOT / movie_sdk.ASM_MANIFEST).resolve())
            if any(row.get(k) != owner[k] for k in ("name", "source_path", "size", "scope", "target_file")):
                raise ValueError("Unreviewed MOVIE assembly owner")
        else:
            validate_asm_item(row)
        text = (ROOT / row["source_path"]).read_text(encoding="utf-8")
        if row.get("english_particle"):
            from english import particle_source
            text = particle_source(text)
        if row.get("english_asm") or row.get("localized_asm"):
            if row.get("localized_asm"):
                from localized import symbolic_assembly
                text, symbols = symbolic_assembly(text, row["localized_asm"])
            else:
                from english import symbolic_assembly
                text, symbols = symbolic_assembly(text)
            if not symbols or not symbols.items() <= row["linker_symbols"].items():
                raise ValueError(f"Wrong regional assembly bindings: {row['name']}")
        key = sha(json.dumps([row["name"], text, ASM_FLAGS]).encode())[:24]
        directory = ROOT / "local/build/regional-obj" / key
        obj = directory / "function.o"
        if not obj.exists():
            directory.mkdir(parents=True, exist_ok=True)
            (directory / "function.s").write_text(text, encoding="utf-8")
            import threading
            tmp = directory / f"function.{os.getpid()}-{threading.get_ident()}.o"
            subprocess.run(["mipsel-linux-gnu-as", *ASM_FLAGS, "-o", rel(tmp),
                            rel(directory / "function.s")], cwd=ROOT, check=True)
            os.replace(tmp, obj)
        return obj
    body = source_body(ROOT / row["source_path"], row["name"])
    if "ui_language" in row:
        from localized import layout_prefix
        body = layout_prefix(row) + body
    if "menu_language" in row:
        from menu_variants import layout_prefix
        body = layout_prefix(row) + body
    if "title_line_offset" in row:
        body = f"#define TITLE_LINE_OFFSET {row['title_line_offset']}\n" + body
    compiler = row.get("compiler", "gcc-2.7.2-cdk")
    pinned = json.loads((ROOT / "config/matching_toolchain.json").read_text(encoding="utf-8"))
    allowed = {pinned["gcc"]["version"],
               *(entry["version"] for entry in pinned.get("additional_compilers", []))}
    if compiler not in allowed:
        raise ValueError(f"Unsupported compiler: {compiler}")
    flags = row.get("assembler_flags", [])
    extra = row.get("compiler_extra_flags", [])
    if extra:
        # Only the flags from this routine's tracked US owner are eligible.
        from regional import us_functions
        if row.get("us_manifest") == "movie_sdk_c":
            import movie_sdk
            owner, = [us for us in movie_sdk.load(movie_sdk.C_MANIFEST)["functions"]
                      if us["name"] == row["name"] and us["source_path"] == row["source_path"]]
        elif row.get("target_file", "").startswith(("MISSION/", "BNR/")):
            from overlay_progress import mission_functions
            owner, = [us for us in mission_functions()
                      if all(us[k] == row[k] for k in ("name", "source_path", "target_file"))]
        else:
            owner, = [us for _, us in us_functions() if us["name"] == row["name"]]
        if extra != owner.get("compiler_extra_flags"):
            raise ValueError(f"Unverified compiler flags: {row['name']}")
    header = (ROOT / "include/sf/recovered.h").read_bytes()
    key = sha(json.dumps([row["name"], body, compiler, flags, extra]).encode() + header)[:24]
    directory = ROOT / "local/build/regional-obj" / key
    obj = directory / "function.o"
    if obj.exists():
        return obj
    directory.mkdir(parents=True, exist_ok=True)
    import threading
    tag = f"{os.getpid()}-{threading.get_ident()}"
    c_path, pp_path, asm_path = (directory / f"function.{tag}.{s}" for s in ("c", "i", "s"))
    c_path.write_text('#include "sf/recovered.h"\n' + body + "\n", encoding="utf-8")
    subprocess.run(["cpp", "-P", "-DSF_PS1_MATCHING", "-nostdinc", "-Itools/ps1_compat",
                    "-Iinclude", rel(c_path), "-o", rel(pp_path)], cwd=ROOT, check=True)
    subprocess.run([f"local/toolchain/{compiler}/cc1", "-quiet", "-O2", "-G8", "-mips1",
                    "-mcpu=3000", "-msoft-float", *extra, rel(pp_path), "-o", rel(asm_path)],
                   cwd=ROOT, check=True)
    tmp = directory / f"function.{tag}.o"
    with asm_path.open("rb") as assembly:
        subprocess.run(["python3", "tools/maspsx_adapter.py", "--aspsx-version=2.77",
                        "--run-assembler", *flags, "-o", rel(tmp)],
                       stdin=assembly, cwd=ROOT, check=True)
    final_asm = directory / "function.s"
    if not final_asm.exists():
        os.replace(asm_path, final_asm)
    os.replace(tmp, obj)
    for leftover in (c_path, pp_path, asm_path):
        if leftover.exists():
            leftover.unlink()
    return obj


def target_bytes(row, files):
    from match_shared import target_code
    scope = row.get("scope", "main_core")
    if scope == "main_core":
        return target_code(files["exe"], int(row["address"], 16), row["size"])
    data = files[row["target_file"]]
    if sha(data) != row["target_file_sha256"]:
        raise ValueError(f"Overlay fingerprint changed: {row['name']}")
    offset = int(row["target_file_offset"], 16)
    return data[offset:offset + row["size"]]


def overlay_extent_matches(row, symbol, text, compiled):
    """Require one complete allocation and only the expected assembler fill."""
    from match_shared import alignment_pad_ok
    size = row["size"]
    return (symbol["size"] == size == len(compiled)
            and text == compiled + bytes(-size % 16)
            and ("unowned_alignment_pad" not in row
                 or alignment_pad_ok(text, size, row["unowned_alignment_pad"])))


def link(version, row, obj, files):
    from elf32 import function_bytes, read_elf, write_text_elf
    from match_shared import linker_script, rdata_address, rdata_bytes, rdata_matches, target_code
    name, address = row["name"], int(row["address"], 16)
    from bootstrap_matching import unit_dir
    directory = ROOT / "local/build" / version / unit_dir(name)
    directory.mkdir(parents=True, exist_ok=True)
    asm = (obj.parent / "function.s").read_text(encoding="utf-8")
    ld_path, elf_path = directory / "function.ld", directory / "function.elf"
    # Jump-table routines: this build's own table address (derived per build by
    # regional.py) so the lui/addiu and the table's code addresses come out right.
    tables_at = rdata_address(row)
    ld_path.write_text(linker_script(address, name, row.get("linker_symbols", {}), asm,
                                     tables_at, row.get("absolute_symbols")),
                       encoding="utf-8")
    subprocess.run(["mipsel-linux-gnu-ld", "-T", rel(ld_path), "-e", name, "-o",
                    rel(elf_path), rel(obj)], cwd=ROOT, check=True)
    symbols = [s for s in read_elf(elf_path)["symbols"] if s["name"] == name and s["type"] == 2]
    if len(symbols) != 1 or symbols[0]["value"] != address:
        raise ValueError(f"{version}: {name} moved from its configured address")
    compiled = function_bytes(elf_path, name)
    target = target_bytes(row, files) if files else None
    if target is not None:
        write_text_elf(directory / "target.elf", target, address, name)
    write_text_elf(directory / "base.elf", compiled, address, name)
    exact = (len(compiled) == row["size"] and sha(compiled) == row["target_sha256"]
             and (target is None or compiled == target))
    if exact and row.get("english_particle"):
        from english import particle_view
        particle_view(read_elf(elf_path), compiled)
    if exact and row.get("us_manifest") == "movie_sdk_asm":
        from match_shared import text_bytes
        exact = text_bytes(elf_path) == compiled and symbols[0]["size"] == row["size"]
    elif exact and row.get("scope", "main_core") != "main_core":
        from match_shared import text_bytes
        exact = overlay_extent_matches(row, symbols[0], text_bytes(elf_path), compiled)
    elif exact and "unowned_alignment_pad" in row:
        from match_shared import alignment_pad_ok, text_bytes
        exact = alignment_pad_ok(text_bytes(elf_path), row["size"], row["unowned_alignment_pad"])
    if tables_at is not None and row.get("scope", "main_core") != "main_core":
        from overlay_rdata import verify_link
        if exact:
            verify_link(row, elf_path, files[row["target_file"]] if files else None)
    elif tables_at is not None:
        tables = rdata_matches(rdata_bytes(elf_path), row["rdata_sha256"])
        retail_tables = (None if not files or not tables
                         or row.get("scope", "main_core") != "main_core"
                         else target_code(files["exe"], tables_at, len(tables)))
        exact = exact and bool(tables) and (retail_tables is None or tables == retail_tables)
    return {"name": name, "scope": row.get("scope", "main_core"), "address": row["address"],
            "target_size": row["size"], "compiled_size": len(compiled),
            "target_sha256": row["target_sha256"], "compiled_sha256": sha(compiled),
            "exact": exact}


def load_files(manifest, directory):
    exe = (directory / manifest["executable"]).read_bytes()
    if sha(exe) != manifest["target_executable_sha256"]:
        raise ValueError(f"{manifest['version']}: executable fingerprint differs")
    files = {"exe": exe}
    for row in manifest["functions"]:
        if row.get("scope", "main_core") != "main_core" and row["target_file"] not in files:
            files[row["target_file"]] = (directory / row["target_file"]).read_bytes()
    return files


def object_key(row):
    return json.dumps([row["name"], row["source_path"], row.get("compiler"),
                       row.get("assembler_flags", []), row.get("compiler_extra_flags", []),
                       row.get("menu_language"), row.get("ui_language"),
                       row.get("title_line_offset"), row.get("english_asm"), row.get("localized_asm"), row.get("english_particle")])


def run(jobs, retail):
    """jobs: list of (manifest dict, input directory or None, output version)."""
    rows = {}
    for manifest, _, _ in jobs:
        from menu_variants import validate_manifest
        validate_manifest(manifest)
        import title_variants
        title_variants.validate_manifest(manifest)
        from overlay_rdata import FIELDS, LAYOUTS, validate_layout
        if any(r.get("scope", "main_core") != "main_core"
               and (r["name"] in LAYOUTS or FIELDS.intersection(r)) for r in manifest["functions"]):
            path = HERE / "scopes" / (manifest["version"] + ".json")
            validate_layout(manifest, json.loads(path.read_text(encoding="utf-8")))
        for row in manifest["functions"]:
            rows.setdefault(object_key(row), row)
    with ThreadPoolExecutor(JOBS) as pool:
        objects = dict(zip(rows, pool.map(compile_object, rows.values())))
    results = {}
    for manifest, directory, version in jobs:
        files = load_files(manifest, directory) if retail else None
        keyed = [(row, objects[object_key(row)]) for row in manifest["functions"]]
        with ThreadPoolExecutor(JOBS) as pool:
            out = list(pool.map(lambda item: link(version, item[0], item[1], files), keyed))
        result = {"version": version, "target_executable_sha256": manifest["target_executable_sha256"],
                  "verification_mode": "retail_bytes" if retail else "tracked_fingerprints",
                  "functions": out}
        path = ROOT / "local/build" / version / "build.json"
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(json.dumps(result, indent=2) + "\n", encoding="utf-8")
        exact = sum(r["exact"] for r in out)
        print(f"{version}: {exact}/{len(out)} exact "
              f"({sum(r['target_size'] for r in out if r['exact'])} bytes)", flush=True)
        for r in out:
            if not r["exact"]:
                print(f"  nonmatching {r['name']} {r['compiled_size']}/{r['target_size']}")
        results[version] = result
    return results


def main():
    parser = argparse.ArgumentParser(description=__doc__,
                                     formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--retail", action="store_true")
    parser.add_argument("--build", action="append", help="registry id or version (repeatable)")
    parser.add_argument("--manifest", help="explicit manifest (with --input and --version)")
    parser.add_argument("--input")
    parser.add_argument("--images", type=Path, default=Path("local/build/pal-overlay-images"),
                        help="directory of both BINs for each selected retail mission build")
    parser.add_argument("--version")
    parser.add_argument("--worker", action="store_true", help=argparse.SUPPRESS)
    args = parser.parse_args()
    if not args.worker:
        from bootstrap_matching import bootstrap, linux_run
        bootstrap()
        if os.name == "nt":
            linux_run(["python3", "regional/verify.py", "--worker", *sys.argv[1:]])
            return
    registry = json.loads((HERE / "versions.json").read_text(encoding="utf-8"))
    jobs = []
    if args.manifest:
        manifest = json.loads((ROOT / args.manifest).read_text(encoding="utf-8"))
        jobs.append((manifest, ROOT / args.input if args.input else None,
                     args.version or manifest["version"]))
    else:
        for build in registry["builds"]:
            if args.build and build["id"] not in args.build and build["version"] not in args.build:
                continue
            manifest = json.loads((HERE / f"{build['version']}.json").read_text(encoding="utf-8"))
            jobs.append((manifest, ROOT / build["default_input"], build["version"]))
    results = run(jobs, args.retail)
    if not args.manifest and not all(r["exact"] for res in results.values() for r in res["functions"]):
        raise SystemExit(1)
    if not args.manifest:
        from mission_matches import verify
        selected = [b for b in registry["builds"] if b["version"] in results]
        verify(selected, args.retail, ROOT / args.images)
        import english
        import localized
        import english_data
        for build in selected:
            if build["id"] in english.BUILDS or build["id"] in localized.BUILDS:
                inventory = json.loads((HERE / "overlay_inventory.json").read_text(encoding="utf-8"))
                english_data.verify(build, inventory, args.retail)
                import english_overlays
                english_overlays.verify(build, inventory, args.retail, ROOT / args.images)
                import english_main
                english_main.verify(build, inventory, args.retail, ROOT / args.images)


if __name__ == "__main__":
    main()
