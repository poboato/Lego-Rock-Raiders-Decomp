"""Part of the game build (see README.md)."""
import json, os, struct, sys
from paths import R, L
import binfmt

SPECS = [
    ("LegoRR", "extern const unsigned int c_keyCharMap[256];\nconst unsigned int c_keyCharMap[256] = {};", "I", 256, "?c_keyCharMap@LegoRR@@3PBIB"),
    ("Gods98", "extern const int c_SetGlobalVolumePrescaled_realVol[11];\nconst int c_SetGlobalVolumePrescaled_realVol[11] = {};", "i", 11, "?c_SetGlobalVolumePrescaled_realVol@Gods98@@3PBHB"),
    ("LegoRR", "float nerpsMessageTimerValues[3] = {};", "f", 3, "?nerpsMessageTimerValues@LegoRR@@3PAMA"),
    ("LegoRR", "int nerpsHasNextButton = {};", "i", 1, "?nerpsHasNextButton@LegoRR@@3HA"),
    ("LegoRR", "int nerpsBOOL_004a7740 = {};", "i", 1, "?nerpsBOOL_004a7740@LegoRR@@3HA"),
    ("LegoRR", "int g_frontSelectHoverIndex = {};", "i", 1, "?g_frontSelectHoverIndex@LegoRR@@3HA"),
    ("LegoRR", "int g_saveMenuSelectedIndex = {};", "i", 1, "?g_saveMenuSelectedIndex@LegoRR@@3HA"),
    ("LegoRR", "int g_saveMenuOverlayState = {};", "i", 1, "?g_saveMenuOverlayState@LegoRR@@3HA"),
    ("LegoRR", "int g_saveMenuSelectingIndex = {};", "i", 1, "?g_saveMenuSelectingIndex@LegoRR@@3HA"),
    ("LegoRR", "float g_Interface_TIMER_004a3b58 = {};", "f", 1, "?g_Interface_TIMER_004a3b58@LegoRR@@3MA"),
    ("LegoRR", "unsigned int g_Interface_UINT_004a3b5c = {};", "I", 1, "?g_Interface_UINT_004a3b5c@LegoRR@@3IA"),
    ("LegoRR", "float s_objectDamageShakeTimer = {};", "f", 1, "?s_objectDamageShakeTimer@LegoRR@@3MA"),
    ("LegoRR", "unsigned int s_PriorityList_Index = {};", "I", 1, "?s_PriorityList_Index@LegoRR@@3IA"),
    ("LegoRR", "int s_PriorityList_Type = {};", "i", 1, "?s_PriorityList_Type@LegoRR@@3HA"),
    ("Gods98", "int currWadHandle = {};", "i", 1, "?currWadHandle@Gods98@@3HA"),
    ("Gods98", "unsigned int gLCGState = {};", "I", 1, "?gLCGState@Gods98@@3IA"),
]

STRUCTS = [
    ("LegoRR", "struct ColourRGBF { float r, g, b; };", "ColourRGBF", "s_Map3D_HighlightColours", 6, 3,
     "?s_Map3D_HighlightColours@LegoRR@@3PAUColourRGBF@@A", True),
    ("LegoRR", "struct Point2F { float x, y; };", "Point2F", "nerpsIconPos", 1, 2,
     "?nerpsIconPos@LegoRR@@3UPoint2F@@A", True),
]

STRUCTS2 = [
    ("LegoRR", "struct ColourRGBF { float r, g, b; };\nstruct Point2I { int x, y; };\nstruct Vector4F { float x, y, z, w; };",
     "struct RadarMap_Globs {\n\tColourRGBF colourTable[30];\n\tPoint2I highlightBlockPos;\n\tVector4F arrowPointsFrom[20];\n"
     "\tVector4F arrowPointsTo[20];\n\tunsigned int arrowPointCount;\n};",
     "radarmapGlobs", [("f", 90), ("i", 2), ("f", 80), ("f", 80), ("I", 1)], "?radarmapGlobs@LegoRR@@3URadarMap_Globs@1@A"),
    ("LegoRR", "",
     "struct LegoUpdate_Globs {\n\tfloat renameInputTimer;\n\tfloat dripSFXTimer;\n\tfloat ambientSFXTimer;\n"
     "\tfloat dbgRollOffFactorValue;\n\tfloat currentBaseLightLevel;\n};",
     "updateGlobs", [("f", 5)], "?updateGlobs@LegoRR@@3ULegoUpdate_Globs@1@A"),
    ("LegoRR", "",
     "struct TeleporterService;\nstruct Teleporter_Globs {\n\tunsigned int count;\n\tint defaultRandomChance;\n"
     "\tTeleporterService* current;\n\tfloat defaultRadiusGrowth;\n};",
     "teleporterGlobs", [("I", 1), ("i", 1), ("p", 1), ("f", 1)], "?teleporterGlobs@LegoRR@@3UTeleporter_Globs@1@A"),
    ("LegoRR", "", "// ObjectStats (Stats.h, 0x150 bytes): only the leading typeName is set in the constant objects\n"
     "struct ObjectStats {\n\tchar unused_typeName[30];\n\tunsigned char rest[0x150 - 30];\n};",
     "c_ObjectStats_Upgrade", [("b", 0x150)], "?c_ObjectStats_Upgrade@LegoRR@@3UObjectStats@1@A"),
    ("LegoRR", "", "// ObjectStats (Stats.h, 0x150 bytes): only the leading typeName is set in the constant objects\n"
     "struct ObjectStats {\n\tchar unused_typeName[30];\n\tunsigned char rest[0x150 - 30];\n};",
     "c_ObjectStats_Dynamite", [("b", 0x150)], "?c_ObjectStats_Dynamite@LegoRR@@3UObjectStats@1@A"),
    ("LegoRR", "", "// ObjectStats (Stats.h, 0x150 bytes): only the leading typeName is set in the constant objects\n"
     "struct ObjectStats {\n\tchar unused_typeName[30];\n\tunsigned char rest[0x150 - 30];\n};",
     "c_ObjectStats_Barrier", [("b", 0x150)], "?c_ObjectStats_Barrier@LegoRR@@3UObjectStats@1@A"),
    ("LegoRR", "", "// ObjectStats (Stats.h, 0x150 bytes): only the leading typeName is set in the constant objects\n"
     "struct ObjectStats {\n\tchar unused_typeName[30];\n\tunsigned char rest[0x150 - 30];\n};",
     "c_ObjectStats_Other", [("b", 0x150)], "?c_ObjectStats_Other@LegoRR@@3UObjectStats@1@A"),
    ("LegoRR", "", "struct Fallin_Globs {\n\tunsigned int numLandSlidesTillCaveIn;\n};",
     "fallinGlobs", [("I", 1)], "?fallinGlobs@LegoRR@@3UFallin_Globs@1@A"),
]

STRTABLES = [
    ("Gods98", "const char*", "DXModuleName", 8, "?DXModuleName@Gods98@@3PAPBDA"),
]

def cstr_lit(pe, a):
    b = pe.read(a, 512); b = b[:b.find(b"\0")]
    return '"' + "".join(c if 32 <= ord(c) < 127 and c not in '"\\' else "\\x%02x" % ord(c) for c in b.decode("latin1")) + '"'

def flit(v):
    ""
    for p in range(6, 12):
        s = "%.*g" % (p, v)
        if struct.unpack("<f", struct.pack("<f", float(s)))[0] == v or (v != v):
            break
    if "e" not in s and "." not in s and "inf" not in s and "nan" not in s:
        s += ".0"
    return s + "f"

def lit(fmt, raw):
    if fmt == "I": return "0x%08x" % struct.unpack("<I", raw)[0]
    if fmt == "i":
        v = struct.unpack("<i", raw)[0]; return str(v) if v != -2147483648 else "(-2147483647 - 1)"
    return flit(struct.unpack("<f", raw)[0])

def main():
    out = sys.argv[1]; os.makedirs(out, exist_ok=True)
    pe = binfmt.PE(R + "/bin/LegoRR.exe")
    addr = json.load(open(os.path.join(L, "glob", "stock_addr.json")))
    sizes = json.load(open(os.path.join(L, "glob", "sizes.json")))
    meta = []; skipped = []
    def known(mangled):

        if mangled in addr: return True
        skipped.append(mangled); return False
    def emit(name, mangled, text, size):
        a = int(addr[mangled]["stock_addr"], 16)
        if sizes.get(mangled) != size:
            sys.exit("%s: generated size %d differs from VC5 sizeof %s" % (name, size, sizes.get(mangled)))
        fn = "g_%s.cpp" % name
        open(os.path.join(out, fn), "w").write(text)
        meta.append(dict(name=name, mangled=mangled, stock=a, size=size, file=fn))
        return a
    for ns, decl, fmt, n, mangled in SPECS:
        if not known(mangled): continue
        name = mangled[1:].split("@")[0]
        a = int(addr[mangled]["stock_addr"], 16)
        vals = [lit(fmt, pe.read(a + 4 * i, 4)) for i in range(n)]
        body = decl.replace("{}", ("{ " + ", ".join(vals) + " }") if n > 1 else vals[0])
        text = ("// Generated by gen_globals_init.py from bin/LegoRR.exe @0x%08x: %s (%d bytes).\nnamespace %s {\n%s\n}\n"
                % (a, name, 4 * n, ns, body))
        emit(name, mangled, text, 4 * n)
    for ns, sdecl, sname, name, count, nfields, mangled, _ in STRUCTS:
        if not known(mangled): continue
        a = int(addr[mangled]["stock_addr"], 16)
        elems = []
        for e in range(count):
            f = [lit("f", pe.read(a + 4 * (e * nfields + j), 4)) for j in range(nfields)]
            elems.append("{ " + ", ".join(f) + " }")
        if count > 1:
            body = "%s %s[%d] = {\n\t%s\n};" % (sname, name, count, ",\n\t".join(elems))
        else:
            body = "%s %s = %s;" % (sname, name, elems[0])

        text = ("// Generated by gen_globals_init.py from bin/LegoRR.exe @0x%08x: %s (%d bytes).\n%s\nnamespace %s {\n%s\n}\n"
                % (a, name, 4 * nfields * count, sdecl, ns, body))
        emit(name, mangled, text, 4 * nfields * count)
    for ns, prelude, sdef, name, fields, mangled in STRUCTS2:
        if not known(mangled): continue
        a = int(addr[mangled]["stock_addr"], 16); off = 0; vals = []
        for fmt, n in fields:
            for i in range(n):
                if fmt == "b":
                    vals.append(str(pe.read(a + off, 1)[0])); off += 1; continue
                raw = pe.read(a + off, 4); off += 4
                if fmt == "p":
                    if struct.unpack("<I", raw)[0]: sys.exit("%s: pointer field at +%d is not null on the disc" % (name, off - 4))
                    vals.append("0")
                else:
                    vals.append(lit(fmt, raw))
        while len(vals) > 1 and vals[-1] in ("0", "0x00000000", "0.0f"): vals.pop()
        rows = [", ".join(vals[i:i + 8]) for i in range(0, len(vals), 8)]
        sname = sdef.split("struct ")[-1].split(" {")[0]
        body = "%s\n%s %s = {\n\t%s\n};" % (sdef, sname, name, ",\n\t".join(rows))
        text = ("// Generated by gen_globals_init.py from bin/LegoRR.exe @0x%08x: %s (%d bytes).\n%s\nnamespace %s {\n%s\n}\n"
                % (a, name, off, prelude, ns, body))
        emit(name, mangled, text, off)
    for ns, etype, name, n, mangled in STRTABLES:
        if not known(mangled): continue
        a = int(addr[mangled]["stock_addr"], 16)
        ptrs = [struct.unpack("<I", pe.read(a + 4 * i, 4))[0] for i in range(n)]
        lits = [cstr_lit(pe, p) if p else "0" for p in ptrs]
        body = "extern %s %s[%d];\n%s %s[%d] = {\n\t%s\n};" % (etype, name, n, etype, name, n, ",\n\t".join(lits))
        text = ("// Generated by gen_globals_init.py from bin/LegoRR.exe @0x%08x: %s (%d pointers, strings read at each).\n"
                "namespace %s {\n%s\n}\n" % (a, name, n, ns, body))
        emit(name, mangled, text, 4 * n)
        meta[-1]["literals"] = True
    json.dump(meta, open(os.path.join(out, "globals_init.json"), "w"), indent=1)
    print("globals", len(meta), "bytes", sum(m["size"] for m in meta), "skipped (no disc address):", skipped)

if __name__ == "__main__":
    main()
