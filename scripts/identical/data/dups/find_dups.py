"""Part of the game build (see README.md)."""
import glob, sys, re, collections, csv, json
from paths import R
import binfmt
pe = binfmt.PE(R + "/bin/LegoRR.exe"); objdir, out = sys.argv[1:3]
def qual(m):
    if not m.startswith("?"): return m.lstrip("_").split("@")[0]
    mm = re.match(r"\?([A-Za-z0-9_]+)@((?:[A-Za-z0-9_]+@)*)@", m)
    if not mm: return m
    ns = [x for x in mm.group(2).split("@") if x]; return "::".join(list(reversed(ns)) + [mm.group(1)])
stock = collections.defaultdict(list)
for r in csv.DictReader(open(R + "/tables/exe-functions.tsv"), delimiter="\t"):
    if r["status"] == "match": stock[r["name"].split("::")[-1]].append((int(r["address"], 16), int(r["size"])))
defs = collections.defaultdict(list)
for o in sorted(glob.glob(objdir + "/*.obj")):
    c = binfmt.Coff(o)
    for fs, sec in c.defined_functions():
        a, b = c.function_extent(fs, sec); body = bytes(sec.data[a:b])
        mask = {i for off, si, t in sec.relocs if a <= off < b for i in range(off - a, off - a + 4)}
        defs[qual(fs.name).split("::")[-1]].append((fs.name, o.split("/")[-1], body, mask))
def peq(body, mask, s): return len(body) >= len(s) and all(i in mask or body[i] == s[i] for i in range(len(s)))
dup = {}
for n, ds in defs.items():
    if len(ds) < 2 or n not in stock or len(set(stock[n])) != 1: continue
    sa, sz = stock[n][0]; s = pe.read(sa, sz)
    dup[n] = {"stock": hex(sa), "defs": [{"symbol": d[0], "obj": d[1], "size": len(d[2]), "matches": peq(d[2], d[3], s)} for d in ds]}
json.dump(dup, open(out, "w"), indent=1); print("duplicates", len(dup))
