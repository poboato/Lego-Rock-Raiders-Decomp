"""Part of the game build (see README.md)."""
import json, glob, re, os, sys, subprocess, struct, collections
from paths import R, L
G = L + "/glob"
os.environ.setdefault("VCMATCH_VC", R + "/tools/msvc/msvc5")
import vcmatch, binfmt
vcmatch.TSRC = os.path.join(vcmatch.OUT, "msvc", "src")
B = json.load(open(G + "/bound.json")); U = json.load(open(L + "/t2_unresolved.json"))
jobs = collections.defaultdict(list)
for s, r in B["matched"].items():
    f = r["file"] if r["file"].endswith(".cpp") else None
    if not f:
        f = U[s]["objs"][0].replace(".vanilla.obj", "").replace(".obj", "")
        f = f.replace("_", "/", 1) if f.startswith("game_") or f.startswith("engine_") else f
    jobs[f].append((s, "sizeof(%s)" % r["name"]))
for s in U:
    if U[s]["kind"] == "data: C++ global" and s not in B["matched"]:
        o = [x for x in U[s]["objs"] if not x.endswith(".vanilla.obj")][0][:-4]

        cand = [p for p in vcmatch_paths if p.replace("/", "_")[:-4] == o] if False else None
        q = re.sub(r"^.*?\s((?:\w+::)*\w+)$", r"\1", U[s]["demangled"])
        jobs["@" + o].append((s, "sizeof(%s)" % q))
src_files = {os.path.relpath(os.path.join(dp, f), vcmatch.TSRC) for dp, _, fs in os.walk(vcmatch.TSRC) for f in fs if f.endswith(".cpp")}
def resolve(k):
    if not k.startswith("@"): return k
    o = k[1:]; c = [p for p in src_files if p[:-4].replace("/", "_") == o]
    return c[0] if c else None
USE_H = os.environ.get('USE_H') in ('1', '2')
prev = json.load(open(G + '/sizes.json')) if USE_H and os.path.exists(G + '/sizes.json') else {}
out = dict(prev); fails = []
for k, items in sorted(jobs.items()):
    mod = resolve(k)
    if all(s in out for s, _ in items): continue
    if not mod or not os.path.exists(os.path.join(vcmatch.TSRC, mod)): fails.append((k, "no module")); continue
    tag = mod.replace("/", "_")[:-4]
    probe = G + "/probe_%s.cpp" % tag; obj = G + "/probe_%s.obj" % tag
    inc = mod[:-4] + ".h" if USE_H and os.path.exists(os.path.join(vcmatch.TSRC, mod[:-4] + ".h")) else mod
    incs = [inc]
    if os.environ.get('USE_H') == '2':

        for s_, e_ in items:
            if s_ in out: continue
            nm = re.sub(r"^sizeof\((?:\w+::)*(\w+)\)$", r"\1", e_)
            for h in sorted(glob.glob(vcmatch.TSRC + "/**/*.h", recursive=True)):
                if re.search(r"\bextern\b[^;\n]*\b%s\s*(\[|;)" % re.escape(nm), open(h, errors="replace").read()):
                    rel = os.path.relpath(h, vcmatch.TSRC)
                    if rel not in incs: incs.append(rel)
    body = "".join('#include "%s"\n' % i for i in incs) + "".join('extern "C" const unsigned int vcmsz_%d = %s;\n' % (i, e) for i, (s, e) in enumerate(items))
    open(probe, "w").write(body)
    r = subprocess.run(vcmatch.msvc_cmd(probe, obj, mod=mod), env=vcmatch.MSVC_ENV, capture_output=True, text=True, errors="replace", timeout=600)
    if not os.path.exists(obj):
        errs = [l for l in (r.stdout + r.stderr).splitlines() if "error" in l][:3]
        fails.append((mod, errs)); continue
    c = binfmt.Coff(obj)
    for sym in c.symbols.values():
        m = re.match(r"_vcmsz_(\d+)$", sym.name)
        if m and sym.section > 0:
            out[items[int(m.group(1))][0]] = struct.unpack_from("<I", c.sections[sym.section].data, sym.value)[0]
    os.unlink(obj)
json.dump(out, open(G + "/sizes.json", "w"), indent=1)
print("sizes", len(out), "of", sum(len(v) for v in jobs.values()), "; failures:")
for f in fails: print("  ", f)
