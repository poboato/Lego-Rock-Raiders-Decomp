"""The disc exe's import table (read from bin/LegoRR.exe)."""
import struct, json, place
d, secs = place.stock_pe()
pe = struct.unpack_from('<I', d, 0x3c)[0]; osz = struct.unpack_from('<H', d, pe+20)[0]
iva, ivs, iraw = secs['.idata']; ibase = iva - 0x400000
def rd(rva, n): return iraw[rva-ibase:rva-ibase+n]
def u32(rva): return struct.unpack('<I', rd(rva, 4))[0]
def cstr(rva):
    o = rva - ibase; return iraw[o:iraw.index(b'\0', o)].decode()
imp = struct.unpack_from('<I', d, pe+24+96+8)[0]
dlls = []; p = imp
while True:
    ilt, ts, fc, name, iat = struct.unpack('<IIIII', rd(p, 20))
    if not name: break
    fns = []; q = ilt; r = iat
    while u32(q):
        e = u32(q)
        if e & 0x80000000: fns.append(dict(ordinal=e & 0xffff, iat=0x400000 + r, ilt=q))
        else: fns.append(dict(name=cstr(e + 2), hint=struct.unpack('<H', rd(e, 2))[0], hn=e, iat=0x400000 + r, ilt=q))
        q += 4; r += 4
    dlls.append(dict(dll=cstr(name), name_rva=name, ilt=ilt, iat=iat, ts=ts, fc=fc, fns=fns)); p += 20
json.dump(dlls, open(place.ARR + '/stock_imports.json', 'w'), indent=0)
for x in dlls:
    print(x['dll'], hex(x['ilt']), hex(x['iat']), hex(x['name_rva']), len(x['fns']), [(f.get('name') or '#%d' % f['ordinal'], f.get('hint'), hex(f.get('hn', 0))) for f in x['fns'][:3]])
