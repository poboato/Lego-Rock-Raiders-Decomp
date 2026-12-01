"""Where every code section goes in the disc .text, checked against the disc bytes; gaps."""
import json, os, re, struct, sys, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import coffw

MAIN = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
OBJDIR = MAIN + "/build/vcmatch/msvc/obj"
ARR = os.path.join(MAIN, "build", "identical")
HERE = ARR

def stock_pe():
    d = open(MAIN + "/bin/LegoRR.exe", "rb").read()
    pe = struct.unpack_from("<I", d, 0x3C)[0]; n = struct.unpack_from("<H", d, pe + 6)[0]; osz = struct.unpack_from("<H", d, pe + 20)[0]
    secs = {}
    for i in range(n):
        o = pe + 24 + osz + 40 * i
        nm = d[o:o + 8].rstrip(b"\0").decode(); vs, va, rs, ro = struct.unpack_from("<IIII", d, o + 8)
        secs[nm] = (0x400000 + va, vs, d[ro:ro + rs])
    return d, secs

_objcache = {}
def load(path, member=None):
    key = (path, member)
    if key not in _objcache:
        if member is None:
            _objcache[key] = coffw.Obj(open(path, "rb").read(), path)
        else:
            _objcache[key] = coffw.Obj(LIBC[member], member)
    return _objcache[key]

LIBC = {}
for n, b in coffw.lib_members(MAIN + "/tools/msvc/msvc5/LIB/LIBC.LIB"):
    LIBC[n.replace("\\", "/").split("/")[-1].lower()] = b

def check(o, si, addr, text_va, text):
    ""
    s = o.secs[si]; data = s.data
    if data is None: return None
    a = addr - text_va
    if a < 0 or a + len(data) > len(text): return None
    mask = bytearray(len(data))
    for off, _, typ in s.relocs:
        for k in range(4):
            if off + k < len(mask): mask[off + k] = 1
    return sum(1 for i in range(len(data)) if not mask[i] and data[i] != text[a + i])

def main():
    d, secs = stock_pe()
    text_va, text_vs, text = secs[".text"]
    text = text[:text_vs]
    m = json.load(open(ARR + "/map.json")); miss = json.load(open(ARR + "/miss.json"))
    ranges = json.load(open(MAIN + "/tables/archive-body-ranges.json"))
    place = {}; problems = []; used1 = set()

    for k, v in m.items():
        addr = int(k, 16)
        van = os.path.join(OBJDIR, v["obj"].replace(".vanilla.obj", ".obj").replace(".obj", ".vanilla.obj"))
        tried = []; found = None
        for path in ([van] if os.path.exists(van) else []) + [os.path.join(OBJDIR, v["obj"].replace(".vanilla.obj", ".obj"))]:
            o = load(path)
            base = v["name"].split("::")[-1]
            hit = [(i, val, sec) for i, nm, val, sec, typ, st, na in o.symbols() if nm == v["sym"] and sec > 0] or \
                  [(i, val, sec) for i, nm, val, sec, typ, st, na in o.symbols() if sec > 0 and (nm == "_" + base or nm.startswith("?" + base + "@"))]
            if not hit:
                tried.append((os.path.basename(path), "nosym")); continue
            i, val, sec = hit[0]
            start = addr - val
            bad = check(o, sec, start, text_va, text)
            tried.append((os.path.basename(path), bad))
            if bad == 0:
                found = (path, o, sec, start); break
        if not found:
            problems.append(("obj", k, v["sym"], tried)); continue
        path, o, sec, start = found
        if (path, None, sec) in used1:
            problems.append(("twin", k, v["sym"])); continue
        used1.add((path, None, sec))
        place.setdefault(start, dict(addr=start, size=len(o.secs[sec].data), src="obj", file=path, member=None, sec=sec, sym=v["sym"]))

    rng = {(r["member"].lower(), int(r["address"], 16)): r for r in ranges}
    for addr, name, where in miss:
        if "LIBC.LIB/" not in where:
            continue
        mem = where.split("/")[-1].lower(); o = load(None, mem)
        cands = []
        r = rng.get((mem, addr))
        if r:
            cands.append((r["section"], addr - r["offset"]))
        names = {name, "_" + name, "__" + name, name.lstrip("_"), "_" + name.lstrip("_")}
        for i, nm, val, sec, typ, st, na in o.symbols():
            if sec > 0 and nm in names:
                cands.append((sec, addr - val))
        if not cands:
            cands = [(si, addr) for si in range(1, len(o.secs)) if o.secs[si].flags & coffw.CNT_CODE]
        ok = None
        for sec, start in cands:
            if check(o, sec, start, text_va, text) == 0:
                ok = (sec, start); break
        if not ok:
            problems.append(("libc", hex(addr), name, mem, [(s, hex(a), check(o, s, a, text_va, text)) for s, a in cands][:4])); continue
        sec, start = ok
        if (None, mem, sec) in used1:
            problems.append(("twin", hex(addr), name)); continue
        used1.add((None, mem, sec))
        place.setdefault(start, dict(addr=start, size=len(o.secs[sec].data), src="libc", file=None, member=mem, sec=sec, sym=name))

    used = {(p["file"], p["member"], p["sec"]) for p in place.values()}
    pool = []
    import glob
    for path in sorted(glob.glob(OBJDIR + "/*.obj")):
        o = load(path)
        for si in range(1, len(o.secs)):
            if o.secs[si].flags & coffw.CNT_CODE and o.secs[si].data and (path, None, si) not in used:
                pool.append(("obj", path, None, si, o))
    for mem in LIBC:
        o = load(None, mem)
        for si in range(1, len(o.secs)):
            if o.secs[si].flags & coffw.CNT_CODE and o.secs[si].data and (None, mem, si) not in used:
                pool.append(("libc", None, mem, si, o))
    byfirst = collections.defaultdict(list)
    for e in pool:
        byfirst[bytes(e[4].secs[e[3]].data[:1])].append(e)
    def gaps_of(items):
        out = []; cur = text_va
        for p in items:
            if p["addr"] > cur: out.append((cur, p["addr"] - cur))
            cur = max(cur, p["addr"] + p["size"])
        if cur < text_va + text_vs: out.append((cur, text_va + text_vs - cur))
        return out
    for a, n in gaps_of(sorted(place.values(), key=lambda p: p["addr"])):
        cur = a
        while cur < a + n:
            best = None
            for src, path, mem, si, o in byfirst.get(bytes(text[cur - text_va:cur - text_va + 1]), []):
                L = len(o.secs[si].data)
                if cur + L <= a + n and (best is None or L > best[0]) and check(o, si, cur, text_va, text) == 0:
                    if (path, mem, si) not in used:
                        best = (L, src, path, mem, si, o)
            if best and best[0] >= 16:
                L, src, path, mem, si, o = best
                used.add((path, mem, si))
                nm = [x[1] for x in o.symbols() if x[3] == si and x[5] in (2, 3) and not x[1].startswith(".")]
                place[cur] = dict(addr=cur, size=L, src=src + "-gapfit", file=path, member=mem, sec=si, sym=(nm or ["?"])[0])
                cur += L
            else:
                cur += 1
    items = sorted(place.values(), key=lambda p: p["addr"])

    gaps = []; cur = text_va; overl = []
    for p in items:
        if p["addr"] < cur:
            overl.append((hex(p["addr"]), p["sym"], hex(cur)))
        elif p["addr"] > cur:
            gaps.append([cur, p["addr"] - cur])
        cur = max(cur, p["addr"] + p["size"])
    if cur < text_va + text_vs:
        gaps.append([cur, text_va + text_vs - cur])
    json.dump(items, open(HERE + "/placement.json", "w"), indent=0)
    json.dump(gaps, open(HERE + "/gaps.json", "w"))
    placed_bytes = sum(p["size"] for p in items)
    print("placed sections: %d (%d obj, %d libc), %d bytes of %d" % (len(items), sum(p["src"] == "obj" for p in items),
          sum(p["src"] == "libc" for p in items), placed_bytes, text_vs))
    print("problems: %d" % len(problems)); [print("  ", p) for p in problems[:30]]
    print("overlaps: %d" % len(overl)); [print("  ", x) for x in overl[:10]]
    filler = [g for g in gaps]
    allpad = 0; nonpad = []
    for a, n in gaps:
        b = text[a - text_va:a - text_va + n]
        if set(b) <= {0x90, 0xCC, 0x00} : allpad += n
        else: nonpad.append((hex(a), n, b[:12].hex()))
    print("gaps: %d, %d bytes; padding-only %d bytes; other %d ranges, %d bytes" % (len(gaps), sum(n for a, n in gaps), allpad, len(nonpad), sum(n for _, n, _ in nonpad)))
    for x in nonpad[:40]: print("  ", x)

if __name__ == "__main__":
    main()
