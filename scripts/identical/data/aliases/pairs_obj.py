"""Part of the game build (see README.md)."""
import struct, sys
pairs = [l.strip().split(" -> ") for l in open(sys.argv[1]) if " -> " in l]
strtab = bytearray(); syms = bytearray(); idx = 0
def name8(n):
    b = n.encode()
    if len(b) <= 8: return b.ljust(8, b"\0")
    off = 4 + len(strtab); strtab.extend(b + b"\0"); return struct.pack("<II", 0, off)
for w, t in pairs:
    syms += name8(t) + struct.pack("<IhHBB", 0, 0, 0, 2, 0); ti = idx; idx += 1
    syms += name8(w) + struct.pack("<IhHBB", 0, 0, 0, 105, 1); idx += 1
    syms += struct.pack("<II", ti, 3).ljust(18, b"\0"); idx += 1
open(sys.argv[2], "wb").write(struct.pack("<HHIIIHH", 0x14c, 0, 0, 20, idx, 0, 0) + syms + struct.pack("<I", 4 + len(strtab)) + strtab)
print("aliases", len(pairs))
