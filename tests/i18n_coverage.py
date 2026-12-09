#!/usr/bin/env python3
"""Todo texto pasado por i18n::tr("…") en src/ tiene que estar en la tabla de src/model/i18n.cpp,
o en inglés saldría en español. Lo pasa ctest (ver CMakeLists.txt)."""
import pathlib
import re
import sys

raiz = pathlib.Path(__file__).resolve().parent.parent
tabla = (raiz / "src/model/i18n.cpp").read_text(encoding="utf-8")
claves = set(re.findall(r'^\s*\{"((?:[^"\\]|\\.)*)",\s*"', tabla, re.M))
faltan = []
for f in sorted((raiz / "src").rglob("*.cpp")):
    if f.name == "i18n.cpp":
        continue
    for n, linea in enumerate(f.read_text(encoding="utf-8").splitlines(), 1):
        for texto in re.findall(r'i18n::tr\("((?:[^"\\]|\\.)*)"\)', linea):
            if texto not in claves:
                faltan.append(f"{f.relative_to(raiz)}:{n}: «{texto}»")
# Los de tablas que se traducen al pintarlas (menú, ayuda, filas de descargas, zonas, capas).
for f, patron in [("src/view/screens/home_screen.cpp", r'\{"([^"]+)", "([^"]+)"\}'),
                  ("src/view/widgets/help_popup.cpp", r'\{"[^"]+", "([^"]+)"\}'),
                  ("src/view/screens/download_screen.cpp", r'kKeys = \{([^}]+)\}')]:
    texto = (raiz / f).read_text(encoding="utf-8")
    for m in re.finditer(patron, texto, re.S):
        for grupo in m.groups():
            for t in re.findall(r'"([^"]+)"', grupo) if '"' in grupo else [grupo]:
                if re.search(r"[a-záéíóúñ]", t) and t not in claves and t not in ("Tracks",):
                    faltan.append(f"{f}: «{t}»")
if faltan:
    print("Sin traducir:\n  " + "\n  ".join(faltan))
    sys.exit(1)
print(f"i18n_coverage: {len(claves)} textos, todo traducido")
