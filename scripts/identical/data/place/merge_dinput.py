"""Part of the game build (see README.md)."""
import sys, json, os
from paths import L
import binfmt
P = json.load(open(sys.argv[1])); new = []
for obj, base in (("c_dfDIMouse.obj", 0x49b700), ("c_dfDIKeyboard.obj", 0x49b790)):
    c = binfmt.Coff(os.path.join(L, obj))
    sec = next(s for s in c.sections[1:] if s is not None and s.name == ".text" and s.size)
    syms = [x.name for x in c.symbols.values() if x.section == sec.index]
    new.append({"src": obj, "section": sec.index, "name": sec.name, "size": sec.size, "syms": syms, "stock": base, "kind": "source-tu"})
rng = set()
for p in new: rng.update(range(p["stock"], p["stock"] + p["size"]))
P2 = [p for p in P if not any(v in rng for v in range(p["stock"], p["stock"] + p["size"]))] + new
json.dump(P2, open(sys.argv[2], "w"), indent=1); print("placements", len(P2), "added", len(new))
