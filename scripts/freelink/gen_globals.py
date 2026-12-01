"""Part of the game build (see README.md)."""
import json, struct, sys, csv, re, glob, collections
from paths import R, W, D
G = W + "/glob"; L = W
import binfmt, os
out = sys.argv[1]
pe = binfmt.PE(R + "/bin/LegoRR.exe")
U = json.load(open(L + "/t2_unresolved.json")); S = json.load(open(G + "/sizes.json")); SA = json.load(open(G + "/stock_addr.json"))
RAW_END = 0x4a1000 + 0x11e00
LIBC_ALIAS = {"?g_pctype@legacy@@3PAGA": "__pctype", "?g_pcharwidth@legacy@@3HA": "___mb_cur_max"}
GENSRC_DEFS = set()
for _o in sys.argv[2:]:
    for _s in binfmt.Coff(_o).symbols.values():
        if _s.storage == 2 and _s.section > 0: GENSRC_DEFS.add(_s.name)

for _o in glob.glob(L + "/obj3/*.obj"):
    for _s in binfmt.Coff(_o).symbols.values():
        if _s.storage == 2 and _s.section > 0: GENSRC_DEFS.add(_s.name)
want = [s for s, e in U.items() if e["kind"] == "data: C++ global" and s not in LIBC_ALIAS and s not in GENSRC_DEFS]
EXTRA = json.load(open(os.path.join(R, "scripts/identical/data/globals/extra_globals.json")))
for s, v in EXTRA.items():
    if s in GENSRC_DEFS: continue
    want.append(s); S[s] = v["size"]; SA[s] = {"stock_addr": v["stock_addr"]}

def qual(m):
    if not m.startswith("?"): return m.lstrip("_").split("@")[0]
    mm = re.match(r"\?([A-Za-z0-9_]+)@((?:[A-Za-z0-9_]+@)*)@", m)
    if not mm: return None
    ns = [x for x in mm.group(2).split("@") if x]; return "::".join(list(reversed(ns)) + [mm.group(1)])
defs = collections.defaultdict(set)
for o in glob.glob(L + "/obj3/*.obj"):
    for s in binfmt.Coff(o).symbols.values():
        if s.storage == 2 and s.section > 0: defs[qual(s.name)].add(s.name)
fn_at = {int(r["address"], 16): r["name"] for r in csv.DictReader(open(R + "/tables/exe-functions.tsv"), delimiter="\t") if r["status"] == "match"}
lit_at = {}
for r in csv.DictReader(open(R + "/tables/stock-source-data-symbol-map.tsv"), delimiter="\t"):
    if r["symbol"].startswith("??_C@"): lit_at.setdefault(int(r["stock_addr"], 16), r["symbol"])

ents = []
fallback = []
for s in want:
    n = S[s]
    if s in SA: a = int(SA[s]["stock_addr"], 16)
    else: a = None; fallback.append(s)
    ents.append((a, n, s))
placed = sorted((e for e in ents if e[0] is not None), key=lambda e: e[0])
clusters = []
for a, n, s in placed:
    if clusters and a < clusters[-1][1]:
        clusters[-1][1] = max(clusters[-1][1], a + n); clusters[-1][2].append((a, n, s))
    else: clusters.append([a, a + n, [(a, n, s)]])
glob_at = [(a, n, s) for a, n, s in placed]
def glob_containing(t):
    for a, n, s in glob_at:
        if a <= t < a + n: return s, t - a
def cstr(t):
    b = pe.read(t, 256); z = b.find(b"\0")
    return b[:z + 1] if z > 0 and all(32 <= c < 127 or c in (9, 10, 13) for c in b[:z]) else None

data = bytearray(); bss = 0; strs = bytearray(); strsym = {}
sym_list = []
sym_idx = {}
def sym(name, value=0, sec=0, storage=2):
    if name in sym_idx and sec == 0: return sym_idx[name]
    sym_idx[name] = len(sym_list); sym_list.append((name, value, sec, storage)); return sym_idx[name]
relocs = []
DATA, BSS, STR = 1, 2, 3
report = collections.Counter(); unresolved_ptrs = []
for start, end, members in clusters:
    if start < RAW_END:
        while len(data) % 8: data.append(0)
        base = len(data)
        raw = pe.read(start, min(end, RAW_END) - start) + b"\0" * max(0, end - max(start, RAW_END))
        data += raw
        for a, n, s in members: sym(s, base + a - start, DATA)
        for i in range(0, len(raw) - 3, 4):
            t = struct.unpack_from("<I", raw, i)[0]
            if not (0x401000 <= t < 0x772000): continue
            if t in fn_at:
                c = defs.get(fn_at[t]) or defs.get(fn_at[t].split("::")[-1])
                if c and len(c) == 1:
                    relocs.append((base + i, sym(next(iter(c))))); data[base + i:base + i + 4] = b"\0\0\0\0"; report["function"] += 1; continue
                unresolved_ptrs.append(("function", fn_at[t], sorted(c or []))); continue
            if t in lit_at:
                relocs.append((base + i, sym(lit_at[t]))); data[base + i:base + i + 4] = b"\0\0\0\0"; report["literal"] += 1; continue
            g = glob_containing(t)
            if g:
                relocs.append((base + i, sym(g[0]))); data[base + i:base + i + 4] = struct.pack("<I", g[1]); report["global+off"] += 1; continue
            c = cstr(t)
            if c is not None:
                if t not in strsym:
                    strsym[t] = sym("$S%x" % t, len(strs), STR, 3); strs += c
                    while len(strs) % 4: strs.append(0)
                relocs.append((base + i, strsym[t])); data[base + i:base + i + 4] = b"\0\0\0\0"; report["string copy"] += 1; continue
            unresolved_ptrs.append(("unknown", hex(t), s))
    else:
        bss = (bss + 7) & ~7; base = bss; bss += end - start
        for a, n, s in members: sym(s, base + a - start, BSS)
for s in fallback:
    bss = (bss + 7) & ~7; sym(s, bss, BSS); bss += S[s]

weak = []
for w, t in LIBC_ALIAS.items(): weak.append((w, t))

strtab = bytearray()
def name8(n):
    b = n.encode()
    if len(b) <= 8: return b.ljust(8, b"\0")
    off = 4 + len(strtab); strtab.extend(b + b"\0"); return struct.pack("<II", 0, off)
symbytes = bytearray(); count = 0
for name, value, sec, storage in sym_list:
    symbytes += name8(name) + struct.pack("<IhHBB", value, sec, 0, storage, 0); count += 1
for w, t in weak:
    ti = count; symbytes += name8(t) + struct.pack("<IhHBB", 0, 0, 0, 2, 0); count += 1
    symbytes += name8(w) + struct.pack("<IhHBB", 0, 0, 0, 105, 1); count += 1
    symbytes += struct.pack("<II", ti, 3).ljust(18, b"\0"); count += 1
nsec = 3; hdr_end = 20 + 40 * nsec
data_off = hdr_end; rel_off = data_off + len(data); str_off = rel_off + 10 * len(relocs); sym_off = str_off + len(strs)
if len(relocs) > 0xffff: raise SystemExit("too many relocations for one section")
secs = (struct.pack("<8sIIIIIIHHI", b".data", 0, 0, len(data), data_off, rel_off, 0, len(relocs), 0, 0xC0500040) +
        struct.pack("<8sIIIIIIHHI", b".bss", 0, 0, bss, 0, 0, 0, 0, 0, 0xC0500080) +
        struct.pack("<8sIIIIIIHHI", b".rdata", 0, 0, len(strs), str_off, 0, 0, 0, 0, 0x40300040))
hdr = struct.pack("<HHIIIHH", 0x14c, nsec, 0, sym_off, count, 0, 0)
rel = b"".join(struct.pack("<IIH", o, si, 6) for o, si in relocs)
open(out, "wb").write(hdr + secs + bytes(data) + rel + bytes(strs) + bytes(symbytes) + struct.pack("<I", 4 + len(strtab)) + bytes(strtab))
summary = {"globals": len(want), "clusters": len(clusters), "data_bytes": len(data), "bss_bytes": bss, "string_bytes": len(strs),
           "relocs": dict(report), "unresolved_pointers": unresolved_ptrs, "zero_fallback_no_address": [U[s]["demangled"] for s in fallback],
           "libc_aliases": LIBC_ALIAS}
json.dump(summary, open(out + ".json", "w"), indent=1)
print(json.dumps({k: v for k, v in summary.items() if k != "unresolved_pointers"}, indent=1))
print("unresolved pointers:", len(unresolved_ptrs), unresolved_ptrs[:8])
