"""Part of the game build (see README.md)."""
import sys, struct, json
from paths import R, L
import binfmt
c = binfmt.Coff(L + "/nerps_tables.obj"); pe = binfmt.PE(R + "/bin/LegoRR.exe")
tab = next(x for x in c.symbols.values() if x.name.startswith("?c_nerpsFunctions@"))
ops = next(x for x in c.symbols.values() if x.name.startswith("?c_nerpsOperators@"))
sec = c.sections[tab.section]; base = 0x4a5948 - tab.value
place = [{"src": "nerps_tables.obj", "section": tab.section, "name": sec.name, "size": sec.size, "syms": [tab.name, ops.name], "stock": base, "kind": "source-tu"}]
seen = set()
for off, si, t in sec.relocs:
    tg = c.symbols[si]
    if not tg.name.startswith("??_C@") or tg.name in seen: continue
    seen.add(tg.name); sv = struct.unpack_from("<I", pe.read(base + off, 4))[0]; ls = c.sections[tg.section]
    place.append({"src": "nerps_tables.obj", "section": tg.section, "name": ls.name, "size": ls.size, "syms": [tg.name], "stock": sv, "kind": "source-tu"})
P = [p for p in json.load(open(sys.argv[1])) if p["src"] != "game_Shortcuts.obj"]
existing = {s: p for p in P for s in p["syms"]}
newp = [p for p in place if not (p["syms"][0].startswith("??_C@") and p["syms"][0] in existing and existing[p["syms"][0]]["stock"] == p["stock"])]
rng = set()
for p in newp: rng.update(range(p["stock"], p["stock"] + p["size"]))
P2 = [p for p in P if not any(v in rng for v in range(p["stock"], p["stock"] + p["size"]))] + newp
json.dump(P2, open(sys.argv[2], "w"), indent=1); print("placements", len(P2), "added", len(newp))
