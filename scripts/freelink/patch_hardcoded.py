"""Part of the game build (see README.md)."""
import sys, re, json, struct, csv, os, shutil, glob, collections
from paths import R, W
import binfmt
L = W
hits_f, exe, mapf, src, dst, consts_out = sys.argv[1:7]
pe = binfmt.PE(R + "/bin/LegoRR.exe"); sraw = open(R + "/bin/LegoRR.exe", "rb").read()
H = json.load(open(hits_f))
SA = json.load(open(L + "/glob/stock_addr.json")); S = json.load(open(L + "/glob/sizes.json"))
globs = sorted((int(e["stock_addr"], 16), S.get(s, 4), s) for s, e in SA.items())
def qual(m):
    mm = re.match(r"\?([A-Za-z0-9_]+)@((?:[A-Za-z0-9_]+@)*)@", m)
    if not mm: return m.lstrip("_").split("@")[0]
    ns = [x for x in mm.group(2).split("@") if x]; return "::".join(list(reversed(ns)) + [mm.group(1)])
fn_at = {int(r["address"], 16): r["name"] for r in csv.DictReader(open(R + "/tables/exe-functions.tsv"), delimiter="\t") if r["status"] == "match"}
defs = collections.defaultdict(set)
for o in glob.glob(src + "/*.obj"):
    for s in binfmt.Coff(o).symbols.values():
        if s.storage == 2 and s.section > 0: defs[qual(s.name)].add(s.name)
def u32(off): return struct.unpack_from("<I", sraw, off)[0]
opt = u32(0x3c) + 24; d = pe.rva_to_off(u32(opt + 104)); iat = {}
while True:
    ilt, _, _, nrva, iat_rva = struct.unpack_from("<IIIII", sraw, d)
    if not nrva: break
    t = pe.rva_to_off(ilt or iat_rva); slot = iat_rva
    while u32(t):
        e = u32(t); iat[0x400000 + slot] = sraw[pe.rva_to_off(e) + 2:].split(b"\0")[0].decode() if not e & 0x80000000 else None; t += 4; slot += 4
    d += 20

libnames = set()
for p in glob.glob(R + "/tools/msvc/msvc5/LIB/*.LIB"):
    libnames |= {m.decode() for m in re.findall(rb"(__imp__[A-Za-z0-9_]+@\d+)\x00", open(p, "rb").read())}
def imp_sym(name):
    c = [n for n in libnames if n.startswith("__imp__" + name + "@")]
    return c[0] if len(c) == 1 else None
funcs = []
for l in open(mapf, errors="replace"):
    m = re.match(r"\s*0001:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8})\s+f\s+(\S+)", l)
    if m: funcs.append((int(m.group(2), 16), m.group(1), m.group(3)))
fstart = {(o, s): a for a, s, o in funcs}
ours = binfmt.PE(exe)
consts = {}
done_offs = {}
patches = collections.defaultdict(list)
report = []
for key, items in H.items():
    obj, sym = key.split("|")
    for va_s, txt in items:
        va = int(va_s, 16)
        vals = [int(x, 16) for x in re.findall(r"0x([0-9a-f]{6,8})", txt) if 0x401000 <= int(x, 16) < 0x772000]
        if not vals: continue
        v = vals[0]
        if txt.startswith("test") or txt.startswith("and") or txt.startswith("or "):
            report.append(("skip-immediate", obj, sym, txt)); continue

        _c = binfmt.Coff(os.path.join(src, obj)); _fs, _sec = next((f_, s_) for f_, s_ in _c.defined_functions() if f_.name == sym)
        _a0, _a1 = _c.function_extent(_fs, _sec); _body = bytes(_sec.data[_a0:_a1])
        _mask = {i for o_, si_, t_ in _sec.relocs if _a0 <= o_ < _a1 for i in range(o_ - _a0, o_ - _a0 + 4)}
        _cands = [i for i in range(len(_body) - 3) if _body[i:i + 4] == struct.pack("<I", v) and not any(k in _mask for k in range(i, i + 4))]
        _done = done_offs.setdefault((obj, sym), set()); _cands = [i for i in _cands if i not in _done]
        if not _cands: report.append(("not-in-object", obj, sym, txt)); continue
        off = _cands[0]; _done.add(off)
        tgt = None; addend = 0; note = ""
        if v in iat and iat[v]:
            tgt = imp_sym(iat[v]); note = "IAT " + iat[v]
        elif v in fn_at:
            c = defs.get(fn_at[v]) or defs.get(fn_at[v].split("::")[-1]) or set()
            tgt = next(iter(c)) if len(c) == 1 else None; note = "function " + fn_at[v]
        else:
            g = next(((a, n, s) for a, n, s in globs if a <= v < a + max(n, 1)), None)
            if g:
                tgt, addend, note = g[2], v - g[0], "global +%d" % (v - g[0])
            elif 0x49e000 <= v < 0x4a1000:
                consts[v] = pe.read(v, 4); tgt = "_sdc_%08x" % v; note = "rdata const"
        if tgt is None: report.append(("UNRESOLVED", obj, sym, txt)); continue
        patches[obj].append((sym, off, tgt, addend, note)); report.append(("patch", obj, sym, txt, tgt, addend, note))

def write_consts(path):
    strtab = bytearray(); syms = bytearray(); secs = bytearray(); data = bytearray(); n = 0
    items = sorted(consts.items()); hdr_end = 20 + 40 * len(items)
    for i, (a, b4) in enumerate(items):
        secs += struct.pack("<8sIIIIIIHHI", b".rdata", 0, 0, 4, hdr_end + 4 * i, 0, 0, 0, 0, 0x40300040); data += b4
        nm = ("_sdc_%08x" % a).encode(); off = 4 + len(strtab); strtab += nm + b"\0"
        syms += struct.pack("<II", 0, off) + struct.pack("<IhHBB", 0, i + 1, 0, 2, 0); n += 1
    symptr = hdr_end + len(data)
    open(path, "wb").write(struct.pack("<HHIIIHH", 0x14c, len(items), 0, symptr, n, 0, 0) + secs + data + syms + struct.pack("<I", 4 + len(strtab)) + strtab)
write_consts(consts_out)

os.makedirs(dst, exist_ok=True)
for f in glob.glob(src + "/*.obj"): shutil.copy(f, dst)
for obj, plist in patches.items():
    p = os.path.join(dst, obj); b = bytearray(open(p, "rb").read()); c = binfmt.Coff(p)
    nsec = struct.unpack_from("<H", b, 2)[0]; symptr, nsym = struct.unpack_from("<II", b, 8)
    strtab_off = symptr + 18 * nsym; strtab = bytearray(b[strtab_off:]); body = b[:strtab_off]
    new_syms = bytearray(); sym_index = {}
    def sidx(name):
        if name in sym_index: return sym_index[name]
        off = len(strtab); strtab.extend(name.encode() + b"\0")
        sym_index[name] = nsym + len(new_syms) // 18
        new_syms.extend(struct.pack("<II", 0, off) + struct.pack("<IhHBB", 0, 0, 0, 2, 0)); return sym_index[name]
    by_sec = collections.defaultdict(list)
    for sym, off, tgt, addend, note in plist:
        fs, sec = next((fs, sec) for fs, sec in c.defined_functions() if fs.name == sym)
        a0, a1 = c.function_extent(fs, sec); so = a0 + off
        h = 20 + 40 * (sec.index - 1); raw_ptr = struct.unpack_from("<I", body, h + 20)[0]
        struct.pack_into("<I", body, raw_ptr + so, addend & 0xffffffff)
        by_sec[sec.index].append((so, sidx(tgt)))
    tail = bytearray(); base = len(body) + len(new_syms) + len(strtab)
    for si, rl in by_sec.items():
        h = 20 + 40 * (si - 1); rptr = struct.unpack_from("<I", body, h + 24)[0]; nrel = struct.unpack_from("<H", body, h + 32)[0]
        old = bytes(body[rptr:rptr + 10 * nrel]) if nrel else b""
        newtab = old + b"".join(struct.pack("<IIH", so, ix, 6) for so, ix in rl)
        struct.pack_into("<I", body, h + 24, base + len(tail)); struct.pack_into("<H", body, h + 32, nrel + len(rl))
        tail += newtab
    struct.pack_into("<I", body, 12, nsym + len(new_syms) // 18); struct.pack_into("<I", strtab, 0, len(strtab))
    open(p, "wb").write(bytes(body) + bytes(new_syms) + bytes(strtab) + bytes(tail))
json.dump(report, open(os.path.join(os.path.dirname(consts_out), "hardcoded_patches.json"), "w"), indent=1)
for r in report: print(r)
