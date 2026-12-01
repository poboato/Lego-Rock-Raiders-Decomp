"""Part of the game build (see README.md)."""
import json, re, collections, csv, sys, glob, os, struct
from paths import R, L
import binfmt, vcmatch
out = sys.argv[1]; objs = sorted(glob.glob(L + "/obj/*.obj")) + sys.argv[2:]
LIBDIR = R + "/tools/msvc/msvc5/LIB"
LINK_LIBS = ["LIBC.LIB", "KERNEL32.LIB", "USER32.LIB", "GDI32.LIB", "ADVAPI32.LIB", "OLE32.LIB", "WINMM.LIB",
             "VFW32.LIB", "DDRAW.LIB", "DSOUND.LIB", "D3DRM.LIB", "UUID.LIB"]

def lib_publics(path):
    ""
    b = open(path, "rb").read()
    body = b[68:68 + int(b[56:66].decode().strip())]; n = struct.unpack_from(">I", body, 0)[0]
    return {x.decode("latin-1") for x in body[4 + 4 * n:].split(b"\0")[:n]}

def directive_libs(c):
    libs = set()
    for sec in c.sections[1:]:
        if sec is not None and sec.name == ".drectve":
            for m in re.finditer(r"[-/]defaultlib:\"?([^\s\"]+)", sec.data.decode("latin-1"), re.I):
                libs.add(m.group(1).upper() if m.group(1).upper().endswith(".LIB") else m.group(1).upper() + ".LIB")
    return libs

refs = collections.defaultdict(set); defined = set(); libs = set(LINK_LIBS); weak = {}
for o in objs:
    c = binfmt.Coff(o); libs |= directive_libs(c)
    for s in c.symbols.values():
        if s.storage == 2 and (s.section > 0 or s.value > 0): defined.add(s.name)
        elif s.storage == 2 and s.section == 0: refs[s.name].add(os.path.basename(o))
    raw = open(o, "rb").read(); symptr = struct.unpack_from("<I", raw, 8)[0]
    for i, s in c.symbols.items():
        if s.storage == 105:
            weak[s.name] = c.symbols[struct.unpack_from("<I", raw, symptr + 18 * (i + 1))[0]].name
            refs[s.name].add(os.path.basename(o))
libfiles = {f.upper(): os.path.join(LIBDIR, f) for f in os.listdir(LIBDIR)}
for lib in sorted(libs):
    if lib in libfiles: defined |= lib_publics(libfiles[lib])

while True:
    more = {w for w, tg in weak.items() if w not in defined and tg in defined}
    if not more: break
    defined |= more

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))); import coffw
for mname, body in coffw.lib_members(libfiles["LIBC.LIB"]):
    if mname.replace("\\", "/").split("/")[-1].lower() == "wincrt0.obj":
        for k, nm, val, sec, typ, st, na in coffw.Obj(body, mname).symbols():
            if st == 2 and sec == 0 and val == 0: refs[nm].add("LIBC.LIB(wincrt0.obj)")
        break

defs = set()
for o in glob.glob(L + "/obj/*.obj"):
    for s, sec in binfmt.Coff(o).defined_functions(): defs.add(s.name)
cppfn = {re.match(r"\?([A-Za-z0-9_]+)@", d).group(1) for d in defs if re.match(r"\?([A-Za-z0-9_]+)@", d)}
names = {}
for row in csv.reader(open(R + "/tables/functions.tsv"), delimiter="\t"):
    if row and re.match(r"^[0-9a-fA-F]{8}$", row[0]): names[int(row[0], 16)] = row[2]

def paren(s):
    ""
    m = re.search(r"@@[0-3](.*)$", s)
    t = m.group(1) if m else ""
    while t[:1] in ("P", "Q", "R", "S", "A", "B"):
        if t[1:2] in ("6", "7", "8", "9"): return True
        if t[1:2] not in ("A", "B", "C", "D"): return False
        if t[2:3] == "Y": return True
        t = t[2:]
    return False

def kind(s, d):
    if re.search(r"\?vcm_[0-9a-f]{8}@", s): return "vcm: stock function by address"
    if s == "_WinMain@16": return "entry point"
    n = s.lstrip("_").split("@")[0]
    if re.match(r"(IID|CLSID|GUID)_", n) or re.search(r"\?(IID|CLSID|GUID)_\w+@", s): return "GUID constant"
    if s.startswith("?") and re.search(r"@@3|@3[A-Z]", s) and "(" not in d: return "data: C++ global"
    if s.startswith("?"): return "C++ function (no definition)"
    if n.startswith("noinline_"): return "noinline helper"
    if n in cppfn: return "C name -> defined only as C++ (linkage mismatch)"
    return "C name, no definition"

U = {}
for s in sorted(set(refs) - defined):
    d = (vcmatch.msvc_demangle(s) or s) if s.startswith("?") else s
    if s.startswith("?") and paren(s): d = "(*) " + d
    e = {"demangled": d, "kind": kind(s, d), "objs": sorted(refs[s])}
    m = re.search(r"\?vcm_([0-9a-f]{8})@", s)
    if m: e["stock_addr"] = "0x" + m.group(1); e["stock_name"] = names.get(int(m.group(1), 16), "?")
    U[s] = e
json.dump(U, open(out, "w"), indent=1)
cat = collections.defaultdict(list)
for s, e in U.items(): cat[e["kind"]].append(s)
for k, v in sorted(cat.items(), key=lambda kv: -len(kv[1])):
    print("%-50s %4d  e.g. %s" % (k, len(v), ", ".join(sorted(re.sub(r"^[?_]", "", x).split("@")[0] for x in v)[:5])))
print("total", len(U), "libraries", ",".join(sorted(l[:-4] for l in libs if l in libfiles)))
