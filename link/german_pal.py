"""Check the German PAL loader layout before linking the overlay banks."""


def validate(build, bases, gp, bss_start):
    if (build["id"], build["version"]) != ("pal-g", "SCES_022.87_MAIN"):
        raise ValueError("Expected the German PAL release")
    if (bases.get("MAIN"), gp, bss_start) != (0x8000F800, 0x8011E900, 0x8011F114):
        raise ValueError("Unexpected German MAIN layout")
    # Unlike the other PAL releases, TITLE starts exactly at the end of
    # the rounded cache transfer. MENU and MOVIE each have four extra bytes.
    expected = {"BIN/MENU.OVL": 0x80141F40, "BIN/MOVIE.OVL": 0x80141F40,
                "BIN/TITLE.OVL": 0x8014B740, "BIN/INIT.OVL": 0x80158678}
    for file, address in expected.items():
        if bases.get(file) != address:
            raise ValueError(f"Unexpected German load address: {file}")
    for file, address in bases.items():
        if file.startswith("MISSION/") and address != expected["BIN/TITLE.OVL"]:
            raise ValueError(f"Unexpected German mission address: {file}")
