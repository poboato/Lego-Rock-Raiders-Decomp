"""Part of the game build (see README.md)."""
import json, os, sys, struct, tempfile, collections
from paths import R, L
import binfmt
ns = {"__name__": "x"}; exec(open(os.path.join(os.path.dirname(os.path.abspath(__file__)), "place_libc_sites.py")).read().split("def is_data")[0].replace("inp, outp = sys.argv[1:3]", "inp = outp = None"), ns)
coffs, rd = ns["coffs"], ns["rd"]
common = collections.defaultdict(set)
for m, c in coffs.items():
    for s in c.symbols.values():
        if s.storage == 2 and s.section == 0 and s.value > 0: common[s.name].add(s.value)
placed = json.load(open(sys.argv[2]))
votes = collections.defaultdict(collections.Counter)
for e in placed:
    if not e["src"].startswith("libc") or e["member"] not in coffs: continue
    c = coffs[e["member"]]; sec = c.sections[e["sec"]]
    if sec is None: continue
    for off, si, typ in sec.relocs:
        s = c.symbols[si]
        if typ != 6 or s.name not in common or off + 4 > e["size"]: continue
        v = rd(e["addr"] + off, 4)
        if v: votes[s.name][(struct.unpack_from("<I", v)[0] - struct.unpack_from("<I", sec.data, off)[0]) & 0xffffffff] += 1
out = {n: {"stock_addr": "0x%08x" % vc.most_common(1)[0][0], "size": max(common[n]), "sites": sum(vc.values()), "agree": vc.most_common(1)[0][1]} for n, vc in votes.items() if len(vc) == 1}
json.dump(out, open(sys.argv[1], "w"), indent=1); print("COMMON symbols placed", len(out))
