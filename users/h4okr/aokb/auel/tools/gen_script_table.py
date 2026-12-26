"""Génère keys/script_table.h depuis la disposition kbforge : pour chaque touche, les modes d’écriture
(grec, russe, phonétique), sans et avec Maj, où la touche morte transforme le caractère produit.

Usage : uv run python gen_script_table.py <chemin>/auel.toml   (à relancer quand le pilote change)
"""
import sys
import tomllib
from pathlib import Path

# Position XKB → code QMK, pour les touches à caractères (la barre d’espace est exclue à dessein).
KEYS = dict(zip(
    ["TLDE", *(f"AE{i:02d}" for i in range(1, 13)), *(f"AD{i:02d}" for i in range(1, 13)),
     *(f"AC{i:02d}" for i in range(1, 12)), "BKSL", "LSGT", *(f"AB{i:02d}" for i in range(1, 11))],
    "GRV 1 2 3 4 5 6 7 8 9 0 MINS EQL Q W E R T Y U I O P LBRC RBRC "
    "A S D F G H J K L SCLN QUOT NUHS NUBS Z X C V B N M COMM DOT SLSH".split(),
))
# Ordre des modes de scripts.h ; position dont le niveau AltGr porte la touche morte.
MODES = [("greek", "AD01"), ("cyrillic", "AE12"), ("api", "AD11")]


def main(source: str) -> None:
    """Contrôle la place des mortes dans `source`, puis écrit le tableau."""
    layout = tomllib.loads(Path(source).read_text(encoding="utf-8"))
    for dead, position in MODES:
        assert layout["keys"][position][2] == f"dead:{dead}", f"la morte {dead} a quitté {position}"

    rows = []
    for position, keycode in KEYS.items():
        chars = layout["keys"].get(position, [])[:2]
        mask = sum(1 << (mode * 2 + shift)
                   for mode, (dead, _) in enumerate(MODES)
                   for shift, char in enumerate(chars)
                   if char and char in layout["dead"][dead]["map"])
        if mask:
            rows.append(f"    [KC_{keycode}] = 0x{mask:02x}, // « {' '.join(chars)} »")

    target = Path(__file__).parent.parent / "keys" / "script_table.h"
    target.write_text("// Généré par tools/gen_script_table.py : ne pas modifier à la main.\n"
                      "static const uint8_t PROGMEM script_table[] = {\n" + "\n".join(rows) + "\n};\n",
                      encoding="utf-8", newline="\n")


if __name__ == "__main__":
    main(sys.argv[1])
