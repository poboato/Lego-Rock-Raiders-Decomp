"""Part of the game build (see README.md)."""
import glob, json, os, sys, re, struct, tempfile, collections, csv
from paths import R, L
T = R + "/tables/"
import binfmt
pe = binfmt.PE(R + "/bin/LegoRR.exe")
A0, A1 = 0x49e000, 0x4b2e00
img = bytearray(A1 - A0)
for a0, a1 in ((0x49e000, 0x4a0be0), (0x4a1000, 0x4b2e00)):
    img[a0 - A0:a1 - A0] = pe.read(a0, a1 - a0)
MIN = 8
def align_of(flags):
    a = (flags >> 20) & 0xf
    return 1 << (a - 1) if a else 16
def sections_of(path, label):
    c = binfmt.Coff(path)
    for sec in c.sections[1:]:
        if sec is None: continue
        if not (sec.flags & 0x40) or (sec.flags & 0x20) or (sec.flags & 0x800) or sec.size == 0: continue
        if sec.name.startswith(".debug") or sec.name in (".drectve",): continue
        data = bytes(sec.data[:sec.size]); mask = set()
        for off, si, typ in sec.relocs: mask.update(range(off, off + 4))
        syms = [s.name for s in c.symbols.values() if s.section == sec.index]
        yield {"src": label, "section": sec.index, "name": sec.name, "size": sec.size, "align": align_of(sec.flags), "data": data, "mask": mask, "syms": syms,
               "reloc_offs": [off for off, si, typ in sec.relocs if typ == 6 and off + 4 <= sec.size]}
cands = []
for o in sorted(glob.glob(L + "/obj3/*.obj")) + [L + "/guids_sd.obj"]:
    cands += list(sections_of(o, os.path.basename(o)))
def ar_members(path):
    b = open(path, "rb").read(); i = 8; longnames = b""; mem = []
    while i + 60 <= len(b):
        h = b[i:i + 60]; name = h[:16].decode().strip(); size = int(h[48:58].decode().strip()); body = b[i + 60:i + 60 + size]
        if name == "//": longnames = body
        elif name.startswith("/") and name[1:].isdigit():
            o = int(name[1:]); mem.append((longnames[o:].split(b"\0")[0].split(b"\n")[0].decode().rstrip("/").replace("\\", "/").split("/")[-1], body))
        elif name not in ("/", "", "//"): mem.append((name.rstrip("/"), body))
        i += 60 + size + (size & 1)
    return mem
for mname, body in ar_members(R + "/tools/msvc/msvc5/LIB/LIBC.LIB"):
    if not mname.lower().endswith(".obj"): continue
    fd, p = tempfile.mkstemp(suffix=".obj", dir=L + "/data"); os.write(fd, body); os.close(fd)
    try: cands += list(sections_of(p, "LIBC:" + mname))
    except Exception: pass
    finally: os.unlink(p)
evid = collections.defaultdict(set)
for r in csv.DictReader(open(T + "stock-source-data-symbol-map.tsv"), delimiter="\t"): evid[r["symbol"]].add(int(r["stock_addr"], 16))
def occurrences(c):
    d, m = c["data"], c["mask"]

    keypos = next((i for i in range(len(d)) if all(j not in m for j in range(i, min(i + 4, len(d))))), None)
    if keypos is None: return []
    key = d[keypos:keypos + min(16, len(d) - keypos)]
    key = key[:next((k for k in range(len(key)) if keypos + k in m), len(key))]
    res = []; start = 0
    while True:
        i = img.find(key, start)
        if i < 0: break
        base = i - keypos
        if base >= 0 and (A0 + base) % c["align"] == 0 and base + len(d) <= len(img) and all(j in m or img[base + j] == d[j] for j in range(len(d))):

            if all(0x400000 <= struct.unpack_from("<I", img, base + o)[0] < 0x780000 for o in c["reloc_offs"]):
                res.append(A0 + base)
        start = i + 1
    return res
placed = []; amb = 0; small_ok = 0
for c in cands:
    if c["size"] < MIN and not any(s in evid for s in c["syms"]): continue
    unmasked = sum(1 for i in range(c["size"]) if i not in c["mask"])
    if unmasked < MIN or unmasked * 2 < c["size"]:
        if not any(s in evid for s in c["syms"]): continue
    occ = occurrences(c)
    if c["size"] < MIN or unmasked < MIN or unmasked * 2 < c["size"]:
        ev = set().union(*(evid[s] for s in c["syms"] if s in evid))
        occ = [o for o in occ if o in ev]
    if len(occ) == 1: placed.append({k: c[k] for k in ("src", "section", "name", "size", "syms")} | {"stock": occ[0]})
    elif len(occ) > 1: amb += 1

placed.sort(key=lambda p: -p["size"]); taken = {}; final = []
for p in placed:
    rng = range(p["stock"], p["stock"] + p["size"])
    if any(v in taken for v in rng): continue
    for v in rng: taken[v] = p["src"]
    final.append(p)
json.dump(final, open(L + "/data/placements.json", "w"), indent=1)
cnt = collections.Counter()
for name, a0, a1 in ((".rdata", 0x49e000, 0x4a0be0), (".data", 0x4a1000, 0x4b2e00)):
    c = collections.Counter()
    for v in range(a0, a1):
        t = taken.get(v)
        c["ours" if t and not t.startswith("LIBC") else "LIBC" if t else ("zero" if img[v - A0] == 0 else "UNPLACED")] += 1
    print(name, a1 - a0, dict(c))
print("candidates", len(cands), "placed", len(final), "ambiguous", amb)
