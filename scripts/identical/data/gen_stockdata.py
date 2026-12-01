"""stockdata.obj: the remaining disc data (read from bin/LegoRR.exe) as symbolic sections."""
import json, struct, sys, csv, re, glob, collections, os
from paths import R, L, D
import binfmt
out = sys.argv[1]
pe = binfmt.PE(R + "/bin/LegoRR.exe"); sraw = open(R + "/bin/LegoRR.exe", "rb").read()
SECS = [(".text", 0x49b6f2, 0x49b6f2 + 4302, 0x60101020),
        (".rdata", 0x49e000, 0x4a0be0, 0x40101040), (".data", 0x4a1000, 0x4b2db0, 0xC0101040), (".bss", 0x4b2db0, 0x76ded4, 0xC0101080)]

GUID = (0x49f158, 0x4a0b58)
P = json.load(open(L + "/data/" + __import__("os").environ.get("PLACEMENTS", "placements2.json")))
LO = 0x49b6f2
covered = bytearray(0x76e000 - LO)
def cov(a, n):
    for v in range(max(a, LO), min(a + n, 0x76e000)): covered[v - LO] = 1
for p in P: cov(p["stock"], p["size"])
cov(GUID[0], GUID[1] - GUID[0])

U = json.load(open(L + "/t2_unresolved.json")); SA = json.load(open(L + "/glob/stock_addr.json")); S = json.load(open(L + "/glob/sizes.json"))
for k, v in json.load(open(D + "/globals/extra_globals.json")).items(): SA[k] = {"stock_addr": v["stock_addr"]}; S[k] = v["size"]
LIBC_ALIAS = {"?g_pctype@legacy@@3PAGA", "?g_pcharwidth@legacy@@3HA"}
globs = sorted((int(e["stock_addr"], 16), S[s], s) for s, e in SA.items() if s in S and s not in LIBC_ALIAS)
globs.append((0x49c790, 24, "_c_dfDIKeyboard"))

for _n, _e in json.load(open(L + "/data/libc_common_addr.json")).items():
    _a = int(_e["stock_addr"], 16)
    if not any(covered[v - LO] for v in range(_a, _a + _e["size"])): globs.append((_a, _e["size"], _n))
globs.sort()
GUIDNAMES = {}
for _l in open(L + "/guidblock.c"):
    _m = re.match(r"const GUID (\w+) =", _l)
    if _m: GUIDNAMES[GUID[0] + 16 * len(GUIDNAMES)] = "_" + _m.group(1)
straddle = [(hex(a), n, s) for a, n, s in globs if any(covered[v - LO] for v in range(a, a + n) if LO <= v < 0x76e000)]

gaps = []
for name, a0, a1, fl in SECS:
    v = a0
    while v < a1:
        if covered[v - LO]: v += 1; continue
        s = v
        while v < a1 and not covered[v - LO]: v += 1
        gaps.append((name, s, v, fl))
gap_at = sorted((s, e) for _, s, e, _ in gaps)

def qual(m):
    if not m.startswith("?"): return m.lstrip("_").split("@")[0]
    mm = re.match(r"\?([A-Za-z0-9_]+)@((?:[A-Za-z0-9_]+@)*)@", m)
    if not mm: return None
    ns = [x for x in mm.group(2).split("@") if x]; return "::".join(list(reversed(ns)) + [mm.group(1)])
defs = collections.defaultdict(set)
for o in glob.glob(L + "/obj3/*.obj"):
    for s in binfmt.Coff(o).symbols.values():
        if s.storage == 2 and s.section > 0: defs[qual(s.name)].add(s.name)
fn_sym = {}
for r in csv.DictReader(open(R + "/tables/exe-functions.tsv"), delimiter="\t"):
    if r["status"] != "match": continue
    c = defs.get(r["name"]) or defs.get(r["name"].split("::")[-1])
    if c and len(c) == 1: fn_sym.setdefault(int(r["address"], 16), next(iter(c)))
for f in ("archive-exact-search.tsv", "archive-closure-exact-search.tsv"):
    for r in csv.DictReader(open(R + "/tables/" + f), delimiter="\t"):
        if r["status"] == "match": fn_sym.setdefault(int(r["stock_addr"], 16), "_" + r["object_function"])
placed_ext = []
for p in P:
    if p["src"].startswith("LIBC") or p.get("kind") == "bss-site": continue
    _path = L + "/obj3/" + p["src"] if os.path.exists(L + "/obj3/" + p["src"]) else L + "/" + p["src"]
    c = binfmt.Coff(_path) if not p["src"].startswith("guids") and os.path.exists(_path) else None
    if c is None: continue
    for s in c.symbols.values():
        if s.section == p["section"] and s.storage == 2: placed_ext.append((p["stock"], p["size"], s.name, s.value))
placed_ext.sort()
def u32(off): return struct.unpack_from("<I", sraw, off)[0]
opt = u32(0x3c) + 24; d = pe.rva_to_off(u32(opt + 104)); iat = {}
while True:
    ilt, _, _, nrva, iat_rva = struct.unpack_from("<IIIII", sraw, d)
    if not nrva: break
    t = pe.rva_to_off(ilt or iat_rva); slot = iat_rva
    while u32(t):
        e = u32(t); iat[0x400000 + slot] = sraw[pe.rva_to_off(e) + 2:].split(b"\0")[0].decode() if not e & 0x80000000 else None; t += 4; slot += 4
    d += 20

REAL = set()
for o in glob.glob(L + "/obj3/*.obj"):
    for x in binfmt.Coff(o).symbols.values():
        if x.storage == 2 and x.section > 0: REAL.add(x.name)
import re as _re
_lb = open(R + "/tools/msvc/msvc5/LIB/LIBC.LIB", "rb").read()
REAL |= {m.decode() for m in _re.findall(rb"([_?@$A-Za-z0-9]+)\x00", _lb[:200000])}
def target_symbol(t):
    if t in fn_sym and fn_sym[t] in REAL: return fn_sym[t], 0
    for a, n, s in globs:
        if a <= t < a + max(n, 1): return s, t - a
    for s, e in gap_at:
        if s <= t < e: return "$sdd_%08x" % s, t - s
    for a, n, s, val in placed_ext:
        if a + val <= t < a + n: return s, t - a - val
    if GUID[0] <= t < GUID[1]:
        b = GUID[0] + (t - GUID[0]) // 16 * 16
        return GUIDNAMES.get(b), t - b
    return None, None

strtab = bytearray(); syms = []; secs = []; datas = []; relocs = []
def name8(n):
    b = n.encode()
    if len(b) <= 8: return b.ljust(8, b"\0")
    off = 4 + len(strtab); strtab.extend(b + b"\0"); return struct.pack("<II", 0, off)
sym_index = {}
def add_sym(name, value, sec, storage, aux=b""):
    i = sum(1 + len(x[4]) // 18 for x in syms); syms.append((name, value, sec, storage, aux)); return i
undef = {}
def undef_sym(name):
    if name not in undef: undef[name] = None
    return name
stats = collections.Counter(); pending = []
for k, (name, s, e, fl) in enumerate(gaps):
    secno = k + 1; size = e - s; data = pe.read(s, size) if name != ".bss" else None
    sec_rel = []
    if data is not None:
        data = bytearray(data)
        for off in range((4 - s % 4) % 4, size - 3, 4):
            v = struct.unpack_from("<I", data, off)[0]
            if not (0x401000 <= v < 0x772000): continue
            sym, d_off = target_symbol(v)
            if sym is None:
                if v in iat and iat[v]: sym, d_off = "__imp__%s" % iat[v], 0
                else: stats["raw pointer kept"] += 1; continue
            struct.pack_into("<I", data, off, d_off & 0xffffffff); sec_rel.append((off, sym)); stats["relocated"] += 1
        data = bytes(data)
    secs.append((name, size, fl, len(sec_rel))); datas.append(data); relocs.append(sec_rel)
    pending.append((secno, s, e, size, len(sec_rel)))

for (secno, s, e, size, nrel), (name, _, fl, _) in zip(pending, secs):
    add_sym(name, 0, secno, 3, struct.pack("<IHHIHB", size, nrel, 0, 0, 0, 2).ljust(18, b"\0"))
    sym_index["$sdd_%08x" % s] = add_sym("$sdd_%08x" % s, 0, secno, 2)
    for a, n, g in globs:
        if s <= a < e: sym_index[g] = add_sym(g, a - s, secno, 2); stats["globals defined"] += 1
for sec_rel in relocs:
    for off, sym in sec_rel:
        if sym not in sym_index: sym_index[sym] = add_sym(sym, 0, 0, 2)
nsym = sum(1 + len(x[4]) // 18 for x in syms)
hdr_end = 20 + 40 * len(secs); raw = bytearray(); rel = bytearray(); sech = bytearray()
pos = hdr_end
layout = []
for (name, size, fl, nrel), data in zip(secs, datas):
    dptr = pos if data is not None else 0
    if data is not None: pos += size
    layout.append(dptr)
relpos = []
for sec_rel in relocs: relpos.append(pos if sec_rel else 0); pos += 10 * len(sec_rel)
symptr = pos
for (name, size, fl, nrel), dptr, rp in zip(secs, layout, relpos):
    sech += struct.pack("<8sIIIIIIHHI", name.encode(), 0, 0, size, dptr, rp, 0, nrel, 0, fl)
body = bytearray()
for data in datas:
    if data is not None: body += data
for sec_rel in relocs:
    for off, sym in sec_rel: body += struct.pack("<IIH", off, sym_index[sym], 6)
symbytes = bytearray()
for name, value, sec, storage, aux in syms:
    symbytes += name8(name) + struct.pack("<IhHBB", value, sec, 0, storage, len(aux) // 18) + aux
hdr = struct.pack("<HHIIIHH", 0x14c, len(secs), 0, symptr, nsym, 0, 0)
open(out, "wb").write(hdr + sech + body + symbytes + struct.pack("<I", 4 + len(strtab)) + strtab)
summ = {"sections": len(secs), "bytes": {n: sum(e - s for nm, s, e, _ in gaps if nm == n) for n in (".rdata", ".data", ".bss")},
        "stats": dict(stats), "straddling_globals": straddle, "undefined_targets": sorted(k for k in sym_index if k.startswith("__imp_"))[:20],
        "order": ["$sdd_%08x" % s for _, s, _, _ in gaps]}
json.dump(summ, open(out + ".json", "w"), indent=1)
print(json.dumps({k: v for k, v in summ.items() if k != "order"}, indent=1)[:2500])
