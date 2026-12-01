"""Import libraries in the disc exe's order, built with VC5 LIB."""
import json, os, struct, subprocess, sys, glob
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import coffw, place

HERE = place.ARR
OUT = os.path.join(HERE, "out", "implib")
VC = place.MAIN + "/tools/msvc/msvc5"

def obj(secs, syms):
    ""
    o = coffw.Obj(struct.pack("<HHIIIHH", 0x14C, 0, 0, 0, 0, 0, 0)); o.symraw = []; o.strtab = bytearray(b"\4\0\0\0")
    for nm, fl, data, rel in secs:
        o.secs.append(coffw.Sec(nm.encode().ljust(8, b"\0"), 0, 0, len(data), data, rel, fl))
    for nm, val, sec, typ, st, aux in syms:
        nb = nm.encode("latin-1")
        if len(nb) <= 8: raw8 = nb.ljust(8, b"\0")
        else:
            raw8 = b"\0\0\0\0" + struct.pack("<I", len(o.strtab)); o.strtab += nb + b"\0"
        o.symraw.append(raw8 + struct.pack("<IhHBB", val & 0xffffffff, sec, typ, st, 1 if aux else 0))
        if aux: o.symraw.append(aux)
    o.chars = 0x100
    return o.write()

def secaux(length, nrel, number=0, sel=0):
    return struct.pack("<IHHIHB", length, nrel, 0, 0, number, sel) + b"\0\0\0"

def strip_thunk(secs, syms):
    ""
    secs = secs[1:]
    out = []
    for nm, val, sec, typ, st, aux in syms[2:]:
        if aux and st == 3 and sec > 0:
            L, nrel, nl, ck, num, sel = struct.unpack_from("<IHHIHB", aux)
            aux = struct.pack("<IHHIHB", L, nrel, nl, ck, num - 1 if num else 0, sel) + aux[15:]
        out.append((nm, val, sec - 1 if sec > 0 else sec, typ, st, aux))

    secs = [(n, f, d, [[o, si - 3, t] for o, si, t in r]) for n, f, d, r in secs]
    return secs, out

def decorated():
    ""
    m = {}
    for lib in glob.glob(VC + "/LIB/*.LIB"):
        try: mem = coffw.lib_members(lib)
        except Exception: continue
        for n, b in mem:
            try: o = coffw.Obj(b, n)
            except Exception: continue
            for k, nm, v, s, t, st, na in o.symbols():
                if nm.startswith("__imp__"):
                    base = nm[7:].split("@")[0]
                    m.setdefault(base, nm[6:])
    for f in glob.glob(place.OBJDIR + "/*.obj"):
        o = coffw.Obj(open(f, "rb").read(), f)
        for k, nm, v, s, t, st, na in o.symbols():
            if nm.startswith("__imp__") and s == 0:
                m.setdefault(nm[7:].split("@")[0], nm[6:])
            elif s == 0 and nm.startswith("_") and "@" in nm and not nm.startswith("__"):
                m.setdefault(nm[1:].split("@")[0], nm)

    m.setdefault("DirectInputCreateA", "_DirectInputCreateA@16")
    return m

def main():
    os.makedirs(OUT, exist_ok=True)
    dlls = json.load(open(os.path.join(HERE, "stock_imports.json")))
    dec = decorated()
    env = dict(os.environ, WINEPREFIX=place.MAIN + "/tools/msvc/wineprefix", WINEDEBUG="-all")
    def win(p): return "Z:" + os.path.abspath(p).replace("/", "\\")

    d0, secs0 = place.stock_pe(); tva, tvs, text = secs0[".text"]
    thunked = set(); a = 0x49b6b0
    while text[a - tva:a - tva + 2] == b"\xff\x25":
        thunked.add(struct.unpack_from("<I", text, a - tva + 2)[0]); a += 6
    if True:
        iats = {0x400000 + f["iat"] if f["iat"] < 0x400000 else f["iat"] for x in dlls for f in x["fns"]}
        for ga, gn in json.load(open(os.path.join(place.ARR, "gaps.json"))):
            for q in range(ga, ga + gn - 5):
                if text[q - tva:q - tva + 2] == b"\xff\x25" and struct.unpack_from("<I", text, q - tva + 2)[0] in iats:
                    thunked.add(struct.unpack_from("<I", text, q - tva + 2)[0])
    report = {}
    for x in dlls:
        dll = x["dll"]; stem = dll.rsplit(".", 1)[0]; up = stem.upper()
        d = os.path.join(OUT, stem); os.makedirs(d, exist_ok=True)
        for f in glob.glob(d + "/*.obj"): os.unlink(f)
        files = []

        name = dll.encode() + b"\0"
        if len(name) % 2: name += b"\0"
        files.append(("a_desc.obj", obj(
            [(".idata$2", 0xC0100040, b"\0" * 20, [[12, 2, 7], [0, 5, 7], [16, 6, 7]]), (".idata$6", 0xC0201040, name, [])],
            [("__IMPORT_DESCRIPTOR_" + stem, 0, 1, 0, 2, None), (".idata$2", 0xC0000040, 1, 0, 104, None),
             (".idata$6", 0, 2, 0, 3, secaux(len(name), 0, 0, 1)), ("__dllname_" + stem, 0, 2, 0, 2, None),
             (".idata$4", 0xC0000040, 0, 0, 104, None), (".idata$5", 0xC0000040, 0, 0, 104, None),
             ("__NULL_IMPORT_DESCRIPTOR", 0, 0, 0, 2, None), ("\x7f" + stem + "_NULL_THUNK_DATA", 0, 0, 0, 2, None)])))
        files.append(("b_nulldesc.obj", obj([(".idata$3", 0xC0100040, b"\0" * 20, [])], [("__NULL_IMPORT_DESCRIPTOR", 0, 1, 0, 2, None)])))

        files.append(("c_nullthunk.obj", obj([(".idata$5", 0xC0301040, b"\0" * 4, []), (".idata$4", 0xC0301040, b"\0" * 4, [])],
                                             [(".idata$5", 0, 1, 0, 3, secaux(4, 0, 0, 1)), ("__iatnull_" + stem, 0, 1, 0, 2, None),
                                              (".idata$4", 0, 2, 0, 3, secaux(4, 0, 0, 1)), ("__iltnull_" + stem, 0, 2, 0, 2, None),
                                              ("\x7f" + stem + "_NULL_THUNK_DATA", 0, 1, 0, 2, None)])))
        missing = []
        for i, f in enumerate(x["fns"]):
            if "ordinal" in f:
                base = {"DSOUND": "DirectSoundCreate"}.get(up, "#%d" % f["ordinal"])
                sym = dec.get(base)
                if not sym: missing.append(base); continue
                val = struct.pack("<I", 0x80000000 | f["ordinal"])
                secs = [(".text", 0x60201020, b"\xff\x25\0\0\0\0", [[2, 5, 6]]),
                        (".idata$5", 0xC0301040, val, []), (".idata$4", 0xC0301040, val, [])]
                syms = [(".text", 0, 1, 0, 3, secaux(6, 1, 0, 1)), (sym, 0, 1, 0x20, 2, None),
                        (".idata$5", 0, 2, 0, 3, secaux(4, 0, 0, 1)), ("__imp_" + sym, 0, 2, 0, 2, None),
                        (".idata$4", 0, 3, 0, 3, secaux(4, 0, 0, 1)), ("__ilt_" + sym, 0, 3, 0, 2, None),
                        ("__IMPORT_DESCRIPTOR_" + stem, 0, 0, 0, 2, None)]
            else:
                sym = dec.get(f["name"])
                if not sym: missing.append(f["name"]); continue
                hn = struct.pack("<H", f["hint"]) + f["name"].encode() + b"\0"
                if len(hn) % 2: hn += b"\0"

                secs = [(".text", 0x60201020, b"\xff\x25\0\0\0\0", [[2, 5, 6]]),
                        (".idata$5", 0xC0301040, b"\0" * 4, [[0, 9, 7]]), (".idata$4", 0xC0301040, b"\0" * 4, [[0, 9, 7]]),
                        (".idata$6", 0xC0201040, hn, [])]
                syms = [(".text", 0, 1, 0, 3, secaux(6, 1, 0, 1)), (sym, 0, 1, 0x20, 2, None),
                        (".idata$5", 0, 2, 0, 3, secaux(4, 1, 0, 1)), ("__imp_" + sym, 0, 2, 0, 2, None),
                        (".idata$4", 0, 3, 0, 3, secaux(4, 1, 0, 1)), ("__ilt_" + sym, 0, 3, 0, 2, None),
                        (".idata$6", 0, 4, 0, 3, secaux(len(hn), 0, 0, 1)), ("__hn_" + sym, 0, 4, 0, 2, None),
                        ("__IMPORT_DESCRIPTOR_" + stem, 0, 0, 0, 2, None)]
            if f["iat"] not in thunked:
                secs, syms = strip_thunk(secs, syms)
            files.append(("f%03d.obj" % i, obj(secs, syms)))
        for fn, b in files:
            open(os.path.join(d, fn), "wb").write(b)
        lib = os.path.join(OUT, up + ".LIB")
        open(lib, "wb").write(coffw.write_lib([(dll, b) for fn, b in files]))
        r = type("R", (), {"returncode": 0, "stdout": "", "stderr": ""})()
        report[dll] = dict(functions=len(x["fns"]), missing=missing, lib_exit=r.returncode, out=(r.stdout + r.stderr)[-300:])
        print(dll, len(x["fns"]), "missing", missing, "LIB exit", r.returncode, (r.stdout + r.stderr).strip()[-200:])
    json.dump(report, open(os.path.join(OUT, "report.json"), "w"), indent=1)

if __name__ == "__main__":
    main()
