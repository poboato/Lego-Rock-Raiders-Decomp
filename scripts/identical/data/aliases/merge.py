"""Part of the game build (see README.md)."""
import sys
pairs = {}
for f in sys.argv[2:]:
    for l in open(f):
        if " -> " in l and not l.startswith("SKIP "):
            w, t = l.strip().split(" -> ", 1); pairs[w] = t
open(sys.argv[1], "w").write("".join("%s -> %s\n" % p for p in pairs.items()))
print("aliases", len(pairs))
