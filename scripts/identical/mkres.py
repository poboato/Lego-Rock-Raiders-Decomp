"""The disc exe's resources as a .res (read from bin/LegoRR.exe)."""
import place, struct, sys
d, secs = place.stock_pe()
va, vs, raw = secs['.rsrc']; base = va - 0x400000
res = []
def walk(off, path):
    nn, ni = struct.unpack_from('<HH', raw, off + 12)
    for i in range(nn + ni):
        nid, sub = struct.unpack_from('<II', raw, off + 16 + 8 * i)
        if nid & 0x80000000:
            o = nid & 0x7fffffff; L = struct.unpack_from('<H', raw, o)[0]; key = raw[o + 2:o + 2 + 2 * L].decode('utf-16le')
        else: key = nid
        if sub & 0x80000000: walk(sub & 0x7fffffff, path + [key])
        else:
            drva, dsz, cp, _ = struct.unpack_from('<IIII', raw, sub)
            res.append((drva, path + [key], raw[drva - base:drva - base + dsz]))
walk(0, [])
res.sort()
def idfield(x):
    return struct.pack('<HH', 0xFFFF, x) if isinstance(x, int) else (x.upper() + '\0').encode('utf-16le')
out = bytearray(b'\0\0\0\0\x20\0\0\0\xff\xff\0\0\xff\xff\0\0' + b'\0' * 16)
FLAGS = {3: 0x1010, 14: 0x1030, 5: 0x1030}
for drva, (typ, name, lang), data in res:
    hdr = idfield(typ) + idfield(name)
    if len(hdr) % 4: hdr += b'\0' * (4 - len(hdr) % 4)
    hdr += struct.pack('<IHHII', 0, FLAGS.get(typ, 0x1030), lang, 0, 0)
    out += struct.pack('<II', len(data), 8 + len(hdr)) + hdr + data
    while len(out) % 4: out += b'\0'
open(place.ARR + '/out/stock.res', 'wb').write(out); print(len(res), 'resources', len(out), 'bytes')
