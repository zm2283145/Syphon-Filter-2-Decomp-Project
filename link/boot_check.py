"""Optional, private US boot check using a local PCSX-ReARMed interpreter build."""
import argparse
import hashlib
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from disc_replay import EXECUTABLES, ROOT, TRACKS, verify

REVISION = "e18c57469424764a191275868fa292da5899cb42"
OUTPUT = ROOT / "local/build/combined/SHARED"


def prepare(folder):
    for number, disc in enumerate(EXECUTABLES, 1):
        archive = ROOT / f"local/inputs/Syphon Filter 2 (USA) (Disc {number}).zip"
        track = folder / f"disc{number}.bin"
        with track.open("xb") as stream:
            count, _ = verify(disc, archive, OUTPUT, sink=stream)
        with track.open("rb") as stream:
            digest = hashlib.file_digest(stream, "sha256").hexdigest()
        if count != (34 if number == 1 else 19) or (track.stat().st_size, digest) != TRACKS[disc]:
            raise ValueError(f"Wrong private emulator input for disc {number}")
        track.with_suffix(".cue").write_text(
            f'FILE "{track.name}" BINARY\n  TRACK 01 MODE2/2352\n    INDEX 01 00:00:00\n')
    (folder / "swap.m3u").write_text("disc2.cue\ndisc1.cue\n")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("core", type=Path, help="Local pinned PCSX-ReARMed checkout and build")
    core = parser.parse_args().core.resolve()
    if subprocess.check_output(["git", "rev-parse", "HEAD"], cwd=core, text=True).strip() != REVISION:
        raise ValueError("Unexpected emulator checkout")
    subprocess.run(["git", "diff", "--exit-code", "--quiet", "HEAD", "--"], cwd=core, check=True)
    with TemporaryDirectory(prefix="sf2-check-") as directory:
        folder = Path(directory)
        run = folder / "check"
        subprocess.run(["cc", "-std=c11", "-O2", "-Wall", "-Werror",
                        "-I", core / "deps/libretro-common/include",
                        ROOT / "link/boot_check.c", core / "pcsx_rearmed_libretro.so",
                        "-o", run], check=True)
        prepare(folder)
        for image in ("disc1.cue", "swap.m3u"):
            subprocess.run([run, folder / image, OUTPUT / "overlays"], cwd=folder,
                           check=True, timeout=180)


if __name__ == "__main__":
    main()
