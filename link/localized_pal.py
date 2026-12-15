"""Link continental PAL native objects against both discs of each release."""
import argparse
from pathlib import Path

import english_pal as pal
import localized
import localized_main


def validate(build, bases, gp, bss_start):
    if build["id"] == "pal-g":
        import german_pal
        german_pal.validate(build, bases, gp, bss_start)
        return
    if (build["id"] not in localized.BUILDS or build != pal.regional.build_entry(build["id"])
            or (gp, bss_start, bases["BIN/MENU.OVL"], bases[pal.english_data.FILE],
                bases[pal.TITLE], bases[pal.INIT]) !=
            (0x8011EAA4, 0x8011F2B8, 0x801420E4, 0x801420E4, 0x8014B8E0, 0x80158818)):
        raise ValueError("Unexpected localized PAL memory layout")
    for file, address in bases.items():
        if file.startswith("MISSION/") and address != bases[pal.TITLE]:
            raise ValueError(f"Unexpected localized mission address: {file}")


def run(build, images):
    if build["id"] not in localized.BUILDS:
        raise ValueError("Expected a localized PAL release")
    pal.link_release(build, images, localized_main.Layout(build).shift, "localized-link", validate)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--build", choices=sorted(localized.BUILDS))
    parser.add_argument("--images", type=Path, default=pal.c.BUILD / "pal-overlay-images")
    args = parser.parse_args()
    for release in [args.build] if args.build else sorted(localized.BUILDS):
        run(pal.regional.build_entry(release), args.images)
