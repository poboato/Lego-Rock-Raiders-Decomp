"""Part of the game build (see README.md)."""
import sys, re, glob, json, os
from paths import R
import binfmt
objdir, dups = sys.argv[1:3]
imports = set()
for p in glob.glob(os.path.join(R, "tools/msvc/msvc5/LIB/*.LIB")):
    imports |= {m.decode() for m in re.findall(rb"__imp_(_[A-Za-z0-9_]+@\d+)\x00", open(p, "rb").read())}
shadow = {}
for o in sorted(glob.glob(os.path.join(objdir, "*.obj"))):
    for fs, sec in binfmt.Coff(o).defined_functions():
        if fs.name in imports: shadow.setdefault(fs.name, []).append(os.path.basename(o))
D = json.load(open(dups))
for name, objs in shadow.items():
    D["import-shadow:" + name] = {"stock": "import thunk", "defs": [{"symbol": name, "obj": o, "size": 0, "matches": False} for o in objs]
                                   + [{"symbol": "__sd_import_override_unused__", "obj": "-", "size": 0, "matches": True}]}
json.dump(D, open(dups, "w"), indent=1)
print("import-shadowing definitions:", {k: len(v) for k, v in shadow.items()})
