"""Part of the game build (see README.md)."""
import json, re, struct, sys, glob, collections
from paths import L as D
import binfmt
U = json.load(open(sys.argv[1])); out = sys.argv[2]
defined = set(); undef = set()
for o in glob.glob(D + "/obj/*.obj"):
    for s in binfmt.Coff(o).symbols.values():
        if s.storage == 2: (defined if s.section > 0 else undef).add(s.name)
cxx = collections.defaultdict(set)
for n in defined | set(k for k in U if k.startswith("?")):
    m = re.match(r"\?([A-Za-z0-9_]+)@", n)
    if m: cxx[m.group(1)].add(n)
pairs = []; skipped = []
for s, e in sorted(U.items()):
    if s.startswith("?"): continue
    if s == "_WinMain@16":
        t = [n for n in defined if n.startswith("?Main_WinMain@Gods98@@")]
    else:
        base = s[1:].split("@")[0]
        t = sorted(cxx.get(base, ()))
    if len(t) > 1:
        td = [n for n in t if n in defined]
        if len(td) == 1: t = td
    if len(t) == 1: pairs.append((s, t[0]))
    else: skipped.append((s, t))

for s2 in sorted(k for k in U if k.startswith("?") and k not in defined):
    m = re.match(r"\?([A-Za-z0-9_]+)@@(.*)$", s2)
    if not m: continue
    t = [n for n in cxx.get(m.group(1), ()) if n in defined and n.endswith("@" + m.group(2))]
    if len(t) == 1: pairs.append((s2, t[0]))

strtab = bytearray(); syms = bytearray()
def name8(n):
    b = n.encode()
    if len(b) <= 8: return b.ljust(8, b"\0")
    off = 4 + len(strtab); strtab.extend(b + b"\0"); return struct.pack("<II", 0, off)
idx = 0
for w, t in pairs:
    syms += name8(t) + struct.pack("<IhHBB", 0, 0, 0, 2, 0); ti = idx; idx += 1
    syms += name8(w) + struct.pack("<IhHBB", 0, 0, 0, 105, 1); idx += 1
    syms += struct.pack("<II", ti, 3).ljust(18, b"\0"); idx += 1
hdr = struct.pack("<HHIIIHH", 0x14c, 0, 0, 20, idx, 0, 0)
open(out, "wb").write(hdr + syms + struct.pack("<I", 4 + len(strtab)) + strtab)
open(out + ".txt", "w").write("".join("%s -> %s\n" % p for p in pairs) + "".join("SKIP %s candidates=%s\n" % (s, t) for s, t in skipped))
print("aliases", len(pairs), "skipped", len(skipped))
for s, t in skipped: print("  SKIP", s, t[:3])
