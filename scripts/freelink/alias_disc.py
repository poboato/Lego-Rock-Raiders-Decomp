"""Part of the game build (see README.md)."""
import sys, re, glob, json, os, csv, struct, collections
from paths import R
import binfmt, vcmatch
objdir, unres, out = sys.argv[1:4]; extra = sys.argv[4:]
pe = binfmt.PE(os.path.join(R, "bin/LegoRR.exe"))
rows = list(csv.DictReader(open(os.path.join(R, "tables/exe-functions.tsv")), delimiter="\t"))
match_at = {r["name"]: int(r["address"], 16) for r in rows if r["status"] == "match"}
name_at = {int(r["address"], 16): r["name"] for r in rows}
U = json.load(open(unres))
coffs = {o: binfmt.Coff(o) for o in sorted(glob.glob(os.path.join(objdir, "*.obj"))) + extra}
defined = collections.defaultdict(set)
alldef = set()
for o, c in coffs.items():
    for s in c.symbols.values():
        if s.storage == 2 and s.section > 0:
            alldef.add(s.name)
            q = vcmatch.msvc_demangle(s.name) or s.name
            defined[q].add(s.name)
want = {s for s in U if s not in alldef}
sites = collections.defaultdict(list)
nosite = collections.defaultdict(list)
referrers = collections.defaultdict(set)
for o, c in coffs.items():
    for fs, sec in c.defined_functions():
        q = vcmatch.msvc_demangle(fs.name) or fs.name
        a = match_at.get(q) or match_at.get("LegoRR::" + q) or match_at.get("Gods98::" + q)
        for off, si, ty in sec.relocs:
            n = c.symbols[si].name
            if n not in want:
                continue
            if a is not None and ty == binfmt.REL_I386_REL32:
                sites[n].append(a + off + 4 + struct.unpack("<i", pe.read(a + off, 4))[0])
            elif a is not None and ty == binfmt.REL_I386_DIR32:
                sites[n].append(struct.unpack("<I", pe.read(a + off, 4))[0])
            else:
                nosite[n].append("%s+%x" % (q, off)); referrers[n].add(fs.name)
referenced = set()
for o, c in coffs.items():
    for sec in c.sections:
        if sec is not None and not sec.name.startswith(".debug"):
            referenced |= {c.symbols[si].name for _, si, _ in sec.relocs}
pairs, left = [], []
for s in sorted(want):
    t = set(sites.get(s, []))
    if not t and referrers.get(s) and all(f not in referenced for f in referrers[s]):

        pairs.append((s, "_sd_unreachable", 0, "unreachable callers " + ",".join(sorted(referrers[s])))); continue
    if len(t) != 1:
        left.append("%s: disc targets %s, other sites %s" % (s, sorted("%08x" % x for x in t), nosite.get(s, [])[:3])); continue
    T = t.pop(); f = name_at.get(T)
    if f is None:
        left.append("%s: disc target %08x is not an audited function" % (s, T)); continue
    base = f.split("::")[-1]
    cand = set(defined.get(f, ())) | set(defined.get(base, ())) | set(defined.get(f.rsplit("::", 1)[0] + "::_noinline_" + base, ()))
    cand = {x for x in cand if x != s}
    if len(cand) != 1:
        left.append("%s: disc target %08x %s, our definitions %s" % (s, T, f, sorted(cand))); continue
    pairs.append((s, cand.pop(), T, f))
strtab = bytearray(); syms = bytearray()
def name8(n):
    b = n.encode()
    if len(b) <= 8: return b.ljust(8, b"\0")
    off = 4 + len(strtab); strtab.extend(b + b"\0"); return struct.pack("<II", 0, off)
idx = 0
for w, t, _, _ in pairs:
    syms += name8(t) + struct.pack("<IhHBB", 0, 0, 0, 2, 0); ti = idx; idx += 1
    syms += name8(w) + struct.pack("<IhHBB", 0, 0, 0, 105, 1); idx += 1
    syms += struct.pack("<II", ti, 3).ljust(18, b"\0"); idx += 1
open(out, "wb").write(struct.pack("<HHIIIHH", 0x14c, 0, 0, 20, idx, 0, 0) + syms + struct.pack("<I", 4 + len(strtab)) + strtab)
open(out + ".txt", "w").write("".join("%s -> %s (disc %08x %s)\n" % p for p in pairs) + "".join("LEFT %s\n" % l for l in left))
print("disc-evidence aliases %d, left %d" % (len(pairs), len(left)))
for l in left: print("  LEFT " + l)
