"""Part of the game build (see README.md)."""
import re, json, glob, os
from paths import R, L
SRC = R + "/build/vcmatch/msvc/src"
U = json.load(open(L + "/t2_unresolved.json"))
want = {s: e for s, e in U.items() if e["kind"] == "data: C++ global"}
rows = []
for f in sorted(glob.glob(SRC + "/**/*.cpp", recursive=True)) + sorted(glob.glob(SRC + "/**/*.h", recursive=True)):
    for ln, l in enumerate(open(f, errors="replace"), 1):
        m = re.search(r"vcmatch: bound to (0x[0-9a-fA-F]+): (.*)", l)
        if not m: continue
        decl = m.group(2).strip(); commented = decl.startswith("//")
        d = decl.lstrip("/ ")

        mm = re.match(r"(.+?)\(\s*&\s*([\w:]+)\s*\)\s*((?:\[[^\]]*\])*)\s*=", d) or re.match(r"(.+?)&\s*([\w:]+)\s*()=", d)
        if not mm: rows.append({"addr": m.group(1), "file": os.path.relpath(f, SRC), "line": ln, "decl": d, "parse": "FAIL"}); continue
        rows.append({"addr": m.group(1), "file": os.path.relpath(f, SRC), "line": ln, "type": mm.group(1).strip(), "name": mm.group(2),
                     "dims": mm.group(3), "commented": commented, "decl": d})

def qual(e): return re.sub(r"^.*?([\w]+(?:::\w+)*)$", r"\1", re.sub(r"\[.*$|\)\s*$", "", e["demangled"].replace("(*", "").replace("(&", "")).strip())
byname = {}
for r in rows:
    if "name" in r: byname.setdefault(r["name"], []).append(r)
matched, unmatched = {}, []
for s, e in want.items():
    dq = e["demangled"]
    cands = [r for n, rs in byname.items() for r in rs if re.search(r"(?<![\w:])" + re.escape(n) + r"(?![\w])", dq)]
    cands = sorted(cands, key=lambda r: -len(r["name"]))
    if cands: matched[s] = cands[0]
    else: unmatched.append(dq)
json.dump({"rows": rows, "matched": matched, "unmatched": unmatched}, open(L + "/glob/bound.json", "w"), indent=1)
print("bindings", len(rows), "parse fails", sum(1 for r in rows if r.get("parse") == "FAIL"))
print("unresolved globals", len(want), "matched to a binding", len(matched), "unmatched", len(unmatched))
for d in unmatched[:40]: print("  UNMATCHED", d[:110])
used = {id(r) for r in matched.values()}
print("bindings not needed by the link:", [r.get("name", r["decl"][:40]) for r in rows if id(r) not in used][:30])
