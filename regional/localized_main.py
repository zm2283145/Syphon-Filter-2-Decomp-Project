"""Localized MAIN placements relative to the English PAL link map."""

from pathlib import Path

import english_sdk
from mission_matches import load

HERE = Path(__file__).resolve().parent
PREFIX = "LocalizedData_"
TEXT_TABLES = ("iTextGetCharUVCoords", "iTextGetButton")


class Layout:
    def __init__(self, build):
        self.language = build["id"][4]
        self.german = self.language == "g"
        self.code, self.ro, self.data, base, _ = english_sdk.shifts(build)
        self.runtime = base - english_sdk.MOVIE_BASE
        self.pins = load(HERE / "localized_main.json")[build["version"]]

    def shift(self, address):
        """Translate an English PAL address after the common US relocations."""
        if address < 0x80099850:
            return address
        if address < 0x800BE2E0:
            return address - (0x158 if self.german else 0)
        if address < 0x8010ADF4:
            return address + self.code
        if address < 0x8010B354:
            raise ValueError(f"Unmapped text table {address:#x}")
        if address < 0x80115168:
            return address + self.ro
        if address < 0x8011F390:
            return address + self.data
        if address < 0x8014B000:
            return address + self.runtime
        # German MENU/MOVIE start four bytes earlier relative to TITLE.
        return address + self.runtime + (4 if self.german else 0)

    def relocate(self, obj):
        name = obj["name"]
        src = None
        labels = obj["symbols"]
        if name == "MainRdataTextCoords":
            src = "letters"
            obj["size"] = 192
            del labels["mMiniLetterCoords"]
        if name == "MainRdata_8010AD40":
            src = "accents"
            obj["size"] = 144
            obj["address"] = "0x8010ADB4"
            labels = {"palAccentCoords": "0x8010ADB4", "palButtonAtlas": "0x8010AE10"}
            obj["symbols"] = {k: hex(int(a, 16) + self.code) for k, a in labels.items()}
        else:
            if name == "MainData_8011BD98":
                src = "g_cd_data" if self.german else "cd_data"
            if name == "MainSdata_8011F11C":
                src = "text_sdata"
                obj["size"] -= 28
                labels = {k: v for k, v in labels.items() if not 0x8011F36C <= int(v, 16) < 0x8011F390}
                labels.update(palInvertedExclamation="0x8011F36C", palInvertedQuestion="0x8011F370")
            if name == "MainDataPeekXA":
                src = self.language + "_peek"
                if self.german:
                    obj["size"] -= 4
            if name in ("gXAScenes1", "gXAScenes2"):
                src = self.language + "_xa_scenes" + name[-1]
            obj["symbols"] = {k: hex(self.shift(int(v, 16))) for k, v in labels.items()}
        for part in obj.get("parts", [obj]):
            part["address"] = hex(self.shift(int(part["address"], 16)))
        if src:
            obj["source_path"] = f"regional/src/pal_{src}.c"

    def scripts(self, version, scripts, keys):
        pins = load(HERE / "localized_scripts.json")[version]
        for row in scripts:
            name = row["id"]
            target = pins[name]
            yield dict(name="Script_" + name, size=target["size"], target_sha256=target["sha256"],
                       section="script", source_path=target["source_path"], keys=keys(row))
