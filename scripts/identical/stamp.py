"""PE header time stamps."""
import struct, sys
p, pet, rst = sys.argv[1], int(sys.argv[2], 0), int(sys.argv[3], 0)
d = bytearray(open(p, "rb").read())
pe = struct.unpack_from("<I", d, 0x3C)[0]; struct.pack_into("<I", d, pe + 8, pet)
osz = struct.unpack_from("<H", d, pe + 20)[0]; n = struct.unpack_from("<H", d, pe + 6)[0]
rva = struct.unpack_from("<I", d, pe + 24 + 96 + 16)[0]
for i in range(n):
    o = pe + 24 + osz + 40 * i; vs, va, rs, ro = struct.unpack_from("<IIII", d, o + 8)
    if va == rva: base = ro
def walk(off):
    struct.pack_into("<I", d, base + off + 4, rst)
    nn, ni = struct.unpack_from("<HH", d, base + off + 12)
    for k in range(nn + ni):
        sub = struct.unpack_from("<I", d, base + off + 16 + 8 * k + 4)[0]
        if sub & 0x80000000: walk(sub & 0x7FFFFFFF)
walk(0)
open(p, "wb").write(d)
