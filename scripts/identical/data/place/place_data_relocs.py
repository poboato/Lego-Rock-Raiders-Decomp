"""Part of the game build (see README.md)."""
import sys, struct, json, os, collections
from paths import R, L
import binfmt
pe = binfmt.PE(R + "/bin/LegoRR.exe")
P = json.load(open(sys.argv[1]))
have = {s for p in P for s in p["syms"]}
want = collections.defaultdict(set); where = {}
for p in P:
    path = os.path.join(L, "obj3", p["src"])
    if not p["src"].endswith(".obj") or not os.path.exists(path) or p["name"] != ".data": continue
    c = binfmt.Coff(path); sec = c.sections[p["section"]]
    for off, si, t in sec.relocs:
        tg = c.symbols[si]
        if not tg.name.startswith("??_C@") or tg.name in have: continue
        want[(p["src"], tg.name)].add(struct.unpack_from("<I", pe.read(p["stock"] + off, 4))[0])
        where[(p["src"], tg.name)] = (c, tg)
new = []; bad = []
for k, addrs in sorted(want.items()):
    c, tg = where[k]; ls = c.sections[tg.section]
    if len(addrs) != 1: bad.append((k[1], "sites disagree")); continue
    a = addrs.pop(); data = bytes(ls.data or b"")
    if pe.read(a, len(data)) != data: bad.append((k[1], "bytes differ at %#x" % a)); continue
    new.append({"src": k[0], "section": tg.section, "name": ls.name, "size": ls.size, "syms": [tg.name], "stock": a,
                "kind": "data-reloc"})
rng = set()
for p in new: rng.update(range(p["stock"], p["stock"] + p["size"]))
P2 = [p for p in P if not any(v in rng for v in range(p["stock"], p["stock"] + p["size"]))] + new
json.dump(P2, open(sys.argv[2], "w"), indent=1)
print("place_data_relocs: %d literals placed by data pointers, %d rejected %s" % (len(new), len(bad), bad[:5]))
