"""Part of the game build (see README.md)."""
import sys, json, os
from paths import L
import binfmt
P = json.load(open(sys.argv[1])); meta = json.load(open(sys.argv[3])); base = os.path.dirname(os.path.abspath(sys.argv[3]))
new = []
for m in meta:
    objp = os.path.join(base, m["file"].replace(".cpp", ".obj"))
    c = binfmt.Coff(objp)
    sym = next((x for x in c.symbols.values() if x.name == m["mangled"]), None)
    if sym is None or sym.section <= 0:
        sys.exit("%s: %s not defined (symbols: %s)" % (m["file"], m["mangled"],
                 [x.name for x in c.symbols.values() if x.name.startswith("?")][:5]))
    sec = c.sections[sym.section]
    if sym.value != 0 or sec.size != m["size"]:
        sys.exit("%s: %s at +%d in a %d-byte section, expected +0 in %d" % (m["file"], m["mangled"], sym.value, sec.size, m["size"]))

    new.append({"src": os.path.basename(objp), "section": sec.index, "name": sec.name, "size": sec.size,
                "syms": [m["mangled"]], "stock": m["stock"], "kind": "source-tu"})

from paths import R
pe = binfmt.PE(R + "/bin/LegoRR.exe")
for m in meta:
    if not m.get("literals"): continue
    objp = os.path.join(base, m["file"].replace(".cpp", ".obj")); c = binfmt.Coff(objp)
    sym = next(x for x in c.symbols.values() if x.name == m["mangled"]); sec = c.sections[sym.section]
    for off, si, typ in sec.relocs:
        t = c.symbols[si]
        ptr = int.from_bytes(pe.read(m["stock"] + off, 4), "little")
        ls = c.sections[t.section]
        if not ptr or t.value != 0 or pe.read(ptr, ls.size)[:ls.size].rstrip(b"\0") != bytes(ls.data).rstrip(b"\0"):
            sys.exit("%s: literal %s does not match the disc string at 0x%x" % (m["file"], t.name, ptr))
        new.append({"src": os.path.basename(objp), "section": ls.index, "name": ls.name, "size": ls.size,
                    "syms": [t.name], "stock": ptr, "kind": "source-tu"})
rng = set()
for p in new: rng.update(range(p["stock"], p["stock"] + p["size"]))
P2 = [p for p in P if not any(v in rng for v in range(p["stock"], p["stock"] + p["size"]))] + new
json.dump(P2, open(sys.argv[2], "w"), indent=1); print("placements", len(P2), "added", len(new))
