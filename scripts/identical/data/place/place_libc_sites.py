"""Part of the game build (see README.md)."""
import json, os, sys, struct, tempfile, collections
from paths import R, L
import binfmt
pe = binfmt.PE(R + "/bin/LegoRR.exe")
def rd(va, n):
    try: return pe.read(va, n)
    except Exception: return None
inp, outp = sys.argv[1:3]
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
coffs = {}
for mname, body in ar_members(R + "/tools/msvc/msvc5/LIB/LIBC.LIB"):
    if not mname.lower().endswith(".obj") or mname in coffs: continue
    fd, p = tempfile.mkstemp(suffix=".obj", dir=L + "/data"); os.write(fd, body); os.close(fd)
    try: coffs[mname] = binfmt.Coff(p)
    except Exception: pass
    finally: os.unlink(p)
def is_data(sec): return sec is not None and not (sec.flags & 0x20) and (sec.flags & 0xC0)
extdef = {}
for m, c in coffs.items():
    for s in c.symbols.values():
        if s.storage == 2 and s.section > 0 and is_data(c.sections[s.section]): extdef.setdefault(s.name, (m, s.section, s.value))
placed = json.load(open(sys.argv[3]))
votes = collections.defaultdict(collections.Counter)
for e in placed:
    if not e["src"].startswith("libc") or e["member"] not in coffs: continue
    c = coffs[e["member"]]; sec = c.sections[e["sec"]]
    if sec is None: continue
    for off, si, typ in sec.relocs:
        if typ != 6 or off + 4 > e["size"]: continue
        s = c.symbols[si]; addend = struct.unpack_from("<I", sec.data, off)[0]
        v = rd(e["addr"] + off, 4)
        if v is None: continue
        v = struct.unpack_from("<I", v)[0]
        if s.section > 0 and is_data(c.sections[s.section]): key = (e["member"], s.section); val = s.value
        elif s.section == 0 and s.name in extdef: m2, sec2, val = extdef[s.name]; key = (m2, sec2)
        else: continue
        votes[key][(v - addend - val) & 0xffffffff] += 1
P = json.load(open(inp)); taken = set()
for p in P: taken.update(range(p["stock"], p["stock"] + p["size"]))
have = {(p["src"], p["section"]) for p in P}
new = []; why = collections.Counter()
for (m, si), vc in votes.items():
    if ("LIBC:" + m, si) in have: why["already placed"] += 1; continue
    if len(vc) != 1: why["conflicting sites"] += 1; continue
    base = next(iter(vc)); sec = coffs[m].sections[si]
    if sec.size == 0: continue
    if not (0x49e000 <= base and base + sec.size <= 0x76ded4): why["outside data"] += 1; continue
    if any(v in taken for v in range(base, base + sec.size)): why["overlap"] += 1; continue
    if not (sec.flags & 0x80):
        sb = rd(base, sec.size); mask = {i for o, _, _ in sec.relocs for i in range(o, o + 4)}
        if sb is None or any(i not in mask and sec.data[i] != sb[i] for i in range(sec.size)): why["bytes differ"] += 1; continue
    taken.update(range(base, base + sec.size))
    new.append({"src": "LIBC:" + m, "section": si, "name": sec.name, "size": sec.size,
                "syms": [s.name for s in coffs[m].symbols.values() if s.section == si], "stock": base, "kind": "libc-site"})
json.dump(P + new, open(outp, "w"), indent=1)
print("LIBC data sections placed by LIBC code sites:", len(new), sum(x["size"] for x in new), "bytes;", dict(why))
