"""Part of the game build (see README.md)."""
import json, glob, os, sys, re, struct, csv, collections
from paths import R, L
import binfmt
pe = binfmt.PE(R + "/bin/LegoRR.exe")
def rd(va, n):
    try: return pe.read(va, n)
    except Exception: return None
def qual(m):
    if not m.startswith("?"): return m.lstrip("_").split("@")[0]
    mm = re.match(r"\?([A-Za-z0-9_]+)@((?:[A-Za-z0-9_]+@)*)@", m)
    if not mm: return None
    ns = [x for x in mm.group(2).split("@") if x]; return "::".join(list(reversed(ns)) + [mm.group(1)])
match = collections.defaultdict(list)
for r in csv.DictReader(open(R + "/tables/exe-functions.tsv"), delimiter="\t"):
    if r["status"] == "match": match[r["name"]].append(int(r["address"], 16))
bare = collections.defaultdict(list)
for n, a in match.items(): bare[n.split("::")[-1]] += a
votes = collections.defaultdict(collections.Counter); info = {}
for o in sorted(glob.glob(L + "/obj3/*.obj")):
    c = binfmt.Coff(o); ob = os.path.basename(o)
    for fs, sec in c.defined_functions():
        q = qual(fs.name); a = match.get(q) or (bare.get(q) if q and "::" not in q else None)
        if not a or len(set(a)) != 1: continue
        sva = a[0]; a0, a1 = c.function_extent(fs, sec)
        for off, si, typ in sec.relocs:
            if typ != 6 or not (a0 <= off < a1): continue
            s = c.symbols[si]
            if s.section <= 0: continue
            ds = c.sections[s.section]
            if ds is None or (ds.flags & 0x20) or not (ds.flags & 0xC0): continue
            addend = struct.unpack_from("<I", sec.data, off)[0]
            v = struct.unpack_from("<I", pe.read(sva + off - a0, 4))[0]
            base = (v - addend - s.value) & 0xffffffff
            votes[(ob, s.section)][base] += 1
            info[(ob, s.section)] = (ds.name, ds.size, ds.flags, bytes(ds.data[:ds.size]) if ds.data is not None else None,
                                     {i for r_off, r_si, r_t in ds.relocs for i in range(r_off, r_off + 4)}, [x.name for x in c.symbols.values() if x.section == s.section],
                                     [r_off for r_off, r_si, r_t in ds.relocs if r_t == 6 and r_off + 4 <= ds.size])
P = json.load(open(L + "/data/placements.json"))
have = {(p["src"], p["section"]) for p in P}
taken = {}
for p in P:
    for v in range(p["stock"], p["stock"] + p["size"]): taken[v] = p["src"]
new = []; conflict = 0; badbytes = 0; bss = 0; notimage = 0
for key, vc in votes.items():
    if key in have: continue
    (base, n), = vc.most_common(1)
    if len(vc) > 1 and n < sum(vc.values()) * 0.9: conflict += 1; continue
    name, size, flags, data, mask, syms, _relocs = info[key]
    if flags & 0x80 or data is None:
        bss += 1; new.append({"src": key[0], "section": key[1], "name": name, "size": size, "syms": syms, "stock": base, "kind": "bss-site"}); continue
    sb = rd(base, size)
    if sb is None or any(i not in mask and data[i] != sb[i] for i in range(size)): badbytes += 1; continue

    if any(not (0x400000 <= struct.unpack_from("<I", sb, o)[0] < 0x780000) for o in info[key][6]): notimage += 1; continue
    if any(not (0x400000 <= struct.unpack_from("<I", sb, o)[0] < 0x780000) for o in sorted({m for m in mask if m % 1 == 0 and (m - min(mask)) % 4 == 0} if False else set()) ): badbytes += 1; continue
    if any(v in taken for v in range(base, base + size)): continue
    for v in range(base, base + size): taken[v] = key[0]
    new.append({"src": key[0], "section": key[1], "name": name, "size": size, "syms": syms, "stock": base, "kind": "site"})
json.dump(P + new, open(L + "/data/placements2.json", "w"), indent=1)
print("site-placed sections", sum(1 for x in new if x["kind"] == "site"), "bss sections by site", bss, "conflicting", conflict, "bytes differ", badbytes, "reloc fields not in-image", notimage)
for name, a0, a1 in ((".rdata", 0x49e000, 0x4a0be0), (".data", 0x4a1000, 0x4b2e00)):
    d = pe.read(a0, a1 - a0); c = collections.Counter()
    for v in range(a0, a1):
        t = taken.get(v)
        c["ours" if t and not t.startswith("LIBC") else "LIBC" if t else ("zero" if d[v - a0] == 0 else ("guidblock" if 0x49f158 <= v < 0x4a0b58 else "UNPLACED"))] += 1
    print(name, dict(c))
