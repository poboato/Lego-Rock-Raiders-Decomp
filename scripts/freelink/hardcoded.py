"""Part of the game build (see README.md)."""
import sys, re, struct, glob, os, json, subprocess, collections, bisect
from paths import R
import binfmt
exe, mapf, objdir, out = sys.argv[1:5]
funcs = []
for l in open(mapf, errors="replace"):
    m = re.match(r"\s*0001:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8})\s+f\s+(\S+)", l)
    if m: funcs.append((int(m.group(2), 16), m.group(1), m.group(3)))
funcs.sort(); starts = [f[0] for f in funcs]
coffs = {}; relocs = {}
def reloc_set(obj, sym):
    key = (obj, sym)
    if key in relocs: return relocs[key]
    p = os.path.join(objdir, obj)
    if not os.path.exists(p): relocs[key] = None; return None
    c = coffs.setdefault(obj, binfmt.Coff(p)); res = None
    for fs, sec in c.defined_functions():
        if fs.name == sym:
            a, b = c.function_extent(fs, sec)
            res = {o - a for o, si, t in sec.relocs if a <= o < b}; break
    relocs[key] = res; return res
dis = subprocess.run(["objdump", "-d", "-Mintel", "-j", ".text", exe], capture_output=True, text=True).stdout
hits = collections.defaultdict(list)
for l in dis.splitlines():
    m = re.match(r"\s*([0-9a-f]+):\t([0-9a-f ]+)\t(.*)", l)
    if not m: continue
    va = int(m.group(1), 16); raw = bytes.fromhex(m.group(2).replace(" ", "")); txt = m.group(3)
    for val in set(int(x, 16) for x in re.findall(r"0x([0-9a-f]{6,8})", txt)):
        if not (0x401000 <= val < 0x772000): continue
        if txt.startswith(("call", "j")) and "ds:" not in txt and "[" not in txt: continue
        pos = raw.find(struct.pack("<I", val))
        if pos < 0: continue
        i = bisect.bisect_right(starts, va) - 1
        if i < 0: continue
        fstart, sym, obj = funcs[i]; off = va + pos - fstart
        rs = reloc_set(obj, sym)
        if rs is None: continue
        if off in rs: continue
        hits[(obj, sym)].append((hex(va), txt.strip()))
json.dump({"%s|%s" % k: v for k, v in hits.items()}, open(out, "w"), indent=1)
print("functions with hard-coded image addresses:", len(hits), "instructions:", sum(len(v) for v in hits.values()))
for (o, s), v in sorted(hits.items(), key=lambda kv: -len(kv[1]))[:40]:
    print("  %-30s %-50s %d  %s" % (o[:30], s[:50], len(v), v[0][1][:60]))
