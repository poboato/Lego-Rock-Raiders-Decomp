"""Part of the game build (see README.md)."""
import json, struct, sys, csv, re, glob, collections
from paths import R, L
G = L + "/glob"
import binfmt
pe = binfmt.PE(R + "/bin/LegoRR.exe")
U = json.load(open(L + "/t2_unresolved.json"))
want = {s for s, e in U.items() if e["kind"] == "data: C++ global"}
A = dict(l.strip().split(" -> ") for l in open(L + "/alias.obj.txt") if " -> " in l)
cname = {w: t for w, t in A.items() if t in want}
match = {}
for r in csv.DictReader(open(R + "/tables/exe-functions.tsv"), delimiter="\t"):
    if r["status"] == "match": match.setdefault(r["name"], []).append(int(r["address"], 16))
def qual(m):
    if not m.startswith("?"): return m.lstrip("_").split("@")[0]
    mm = re.match(r"\?([A-Za-z0-9_]+)@((?:[A-Za-z0-9_]+@)*)@", m)
    if not mm: return None
    ns = [x for x in mm.group(2).split("@") if x]; return "::".join(list(reversed(ns)) + [mm.group(1)])
bare = collections.defaultdict(list)
for n, a in match.items(): bare[n.split("::")[-1]].extend(a)
hits = collections.defaultdict(collections.Counter); used = collections.Counter()
for o in sorted(glob.glob(L + "/obj/*.obj")):
    c = binfmt.Coff(o)
    for fs, sec in c.defined_functions():
        q = qual(fs.name)
        addrs = match.get(q) or (bare.get(q) if q and "::" not in q else None)
        if not addrs or len(set(addrs)) != 1: continue
        sa = addrs[0]; a0, a1 = c.function_extent(fs, sec)
        for off, si, typ in sec.relocs:
            if not (a0 <= off < a1) or typ != 6: continue
            tn = c.symbols[si].name; tgt = tn if tn in want else cname.get(tn)
            if not tgt: continue
            addend = struct.unpack_from("<I", sec.data, off)[0]
            v = struct.unpack_from("<I", pe.read(sa + off - a0, 4), 0)[0]
            hits[tgt][(v - addend) & 0xffffffff] += 1; used[tgt] += 1
B = json.load(open(G + "/bound.json"))
out = {}; agree = conflict = 0
for s in sorted(want):
    h = hits.get(s)
    if not h: continue
    (addr, n), = h.most_common(1)
    out[s] = {"stock_addr": "0x%08x" % addr, "sites": used[s], "agree": n, "others": {"0x%08x" % k: v for k, v in h.items() if k != addr}}
    if len(h) == 1: agree += 1
    else: conflict += 1
json.dump(out, open(G + "/stock_addr.json", "w"), indent=1)
print("globals wanted", len(want), "with stock evidence", len(out), "all sites agree", agree, "conflicting", conflict, "no evidence", len(want) - len(out))
moved = sum(1 for s, e in out.items() if s in B["matched"] and int(B["matched"][s]["addr"], 16) != int(e["stock_addr"], 16))
print("of those with an address binding, address differs from the binding:", moved, "of", sum(1 for s in out if s in B["matched"]))
for s, e in list(out.items())[:6]: print("  ", U[s]["demangled"][:50], e["stock_addr"], "sites", e["sites"], "binding", B["matched"].get(s, {}).get("addr"))
for s, e in out.items():
    if e["others"]: print("  CONFLICT", U[s]["demangled"][:50], e["stock_addr"], e["agree"], e["others"])
print("no evidence:", [U[s]["demangled"][:45] for s in want if s not in out])
