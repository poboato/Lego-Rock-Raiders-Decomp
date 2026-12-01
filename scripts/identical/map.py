"""Disc function address -> our object symbol (byte match, relocation fields masked)."""
import sys, glob, struct, collections, json
import os
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
WORK = os.path.join(ROOT, "build", "identical"); os.makedirs(WORK, exist_ok=True)
sys.path.insert(0, os.path.join(ROOT, "scripts", "vcmatch")); import binfmt, vcmatch
byname = collections.defaultdict(list)
R = ROOT
d = open(R + "/bin/LegoRR.exe", "rb").read()
pe = struct.unpack_from('<I', d, 0x3c)[0]; n = struct.unpack_from('<H', d, pe+6)[0]; opt = struct.unpack_from('<H', d, pe+20)[0]
for nm, vs, va, rs, ra in [struct.unpack_from('<8sIIII', d, pe+24+opt+40*i) for i in range(n)]:
    if nm.startswith(b'.text'): tva, tvs, tra = va+0x400000, vs, ra
T = d[tra:tra+tvs]

bysize = collections.defaultdict(list)
for p in sorted(glob.glob(R + "/build/vcmatch/msvc/obj/*.obj")):
    c = binfmt.Coff(p)
    for s, sec in c.defined_functions():
        try: a, b = c.function_extent(s, sec)
        except Exception: continue
        data = bytes(sec.data[a:b]); mask = bytearray(len(data))
        for off, si, ty in sec.relocs:
            if a <= off < b:
                for k in range(4):
                    if off-a+k < len(mask): mask[off-a+k] = 1
        L = len(data)
        while L and data[L-1] in (0x90, 0xcc) and not mask[L-1]: L -= 1
        bysize[L].append((s.name, p.split("/")[-1], data[:L], bytes(mask[:L])))
        dn = vcmatch.msvc_demangle(s.name) or s.name.lstrip('_').split('@')[0]
        byname[dn.split('(')[0].strip()].append((s.name, p.split('/')[-1]))
rows = []
for l in open(R + "/tables/exe-functions.tsv").read().splitlines()[1:]:
    f = l.split("\t")
    if f[1] in ("match", "unmapped"): rows.append((int(f[0], 16), int(f[5]), f[2], f[3])); STRONG = globals().setdefault('STRONG', set()); (STRONG.add(int(f[0], 16)) if f[1] == 'match' else None)

ev = {}
for fn in ("archive-exact-search.tsv", "archive-closure-exact-search.tsv", "all-unmatched-exact-search.tsv"):
    try:
        for l in open(R + "/tables/" + fn).read().splitlines()[1:]:
            g = l.split("\t")
            if len(g) > 7 and g[7] == "match": ev.setdefault(g[0], (g[2], g[3]))
    except OSError: pass
rows = [(a, sz, ev.get("%08x" % a, (nm, md))[0], ev.get("%08x" % a, (nm, md))[1]) if md == "" or nm.startswith("FUN_") else (a, sz, nm, md) for a, sz, nm, md in rows]
out = {}; miss = []; cand_of = {}
for addr, size, name, mod in rows:
    o = addr - tva; cands = []
    for L in range(size, max(size-16, 0), -1):
        for sym, obj, data, mask in bysize.get(L, ()):
            if all(mask[k] or data[k] == T[o+k] for k in range(L)): cands.append((sym, obj, L))
        if cands: break
    short = name.split('::')[-1]
    def nm(c):
        dn = vcmatch.msvc_demangle(c[0]) or c[0].lstrip('_').split('@')[0]
        return dn.split('(')[0].strip().split('::')[-1] == short
    pref = [c for c in cands if nm(c)] or [c for c in cands if mod.replace("/", "_").replace(".cpp", "") in c[1]]
    pick = (pref or cands)
    if not pick:
        named = [x for k, v in byname.items() if k.split('::')[-1] == short for x in v]
        named = [x for x in named if mod.split('/')[-1].replace('.cpp','') in x[1]] or named
        if len(named) >= 1: pick = [(named[0][0], named[0][1], 0)]
    cand_of[addr] = (name, mod, [c for c in (pref or cands)], cands, bool(pref) and addr in STRONG)
    if pick: out["%08x" % addr] = dict(sym=pick[0][0], obj=pick[0][1], name=name, n=len(cands))
    else: miss.append((addr, name, mod))

used = {}
for a in sorted(cand_of):
    k = "%08x" % a
    if k in out and cand_of[a][4]: used.setdefault(out[k]['sym'], k)
for a in sorted(cand_of):
    k = "%08x" % a
    if k not in out or cand_of[a][4]: continue
    name, mod, pref, cands, named = cand_of[a]

    pool = [c for c in pref if c[0] not in used] or [c for c in cands if c[0] not in used]
    pool = [c for c in pool if mod and mod.replace('/', '_').replace('.cpp', '') in c[1]] or pool
    if pool:
        out[k].update(sym=pool[0][0], obj=pool[0][1]); used[pool[0][0]] = k
    elif out[k]['sym'] in used and used[out[k]['sym']] != k:
        out[k]['dup'] = True
    else: used[out[k]['sym']] = k
print("rows sharing a symbol with another row:", sum(1 for v in out.values() if v.get('dup')))
json.dump(out, open(os.path.join(WORK, "map.json"), "w"), indent=0)
json.dump([list(x) for x in miss], open(os.path.join(WORK, "miss.json"), "w"))
print("strict rows (match + other evidence)", len(rows), "mapped", len(out), "missing", len(miss))
for m in miss[:15]: print("  miss %08x %s %s" % m)
amb = [k for k, v in out.items() if v["n"] > 1]
print("ambiguous (several identical bodies)", len(amb))
