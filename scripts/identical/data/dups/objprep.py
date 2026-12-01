"""Part of the game build (see README.md)."""
import json, struct, sys, os, shutil, glob
src, dst, dups, pairs_out = sys.argv[1:5]
os.makedirs(dst, exist_ok=True)
for f in glob.glob(src + "/*.obj"): shutil.copy(f, dst)
D = json.load(open(dups)); removals = {}; pairs = []
for n, e in D.items():
    good = [d for d in e["defs"] if d["matches"]]; bad = [d for d in e["defs"] if not d["matches"]]
    if len(good) != 1 or not bad: continue
    for b in bad:
        removals.setdefault(b["obj"], []).append(b["symbol"]); pairs.append((b["symbol"], good[0]["symbol"]))
counter = 0
for obj, syms in removals.items():
    p = os.path.join(dst, obj); b = bytearray(open(p, "rb").read())
    nsec = struct.unpack_from("<H", b, 2)[0]; symptr, nsym = struct.unpack_from("<II", b, 8)
    strtab_off = symptr + 18 * nsym; strtab = bytearray(b[strtab_off:]); body = b[:strtab_off]
    def name(i):
        raw = body[symptr + 18 * i: symptr + 18 * i + 8]
        if raw[:4] == b"\0\0\0\0": o = struct.unpack_from("<I", raw, 4)[0]; return strtab[o:].split(b"\0")[0].decode()
        return raw.rstrip(b"\0").decode()
    remap = {}; new_syms = bytearray(); i = 0
    while i < nsym:
        naux = body[symptr + 18 * i + 17]
        if body[symptr + 18 * i + 16] == 2 and name(i) in syms:
            sec = struct.unpack_from("<h", body, symptr + 18 * i + 12)[0]
            if sec > 0:
                h = 20 + 40 * (sec - 1); struct.pack_into("<I", body, h + 36, struct.unpack_from("<I", body, h + 36)[0] | 0x800)
                orig = name(i); counter += 1
                body[symptr + 18 * i: symptr + 18 * i + 8] = ("$rm%04d" % counter).encode().ljust(8, b"\0")

                off = len(strtab); strtab_bytes = orig.encode() + b"\0"
                new_index = nsym + len(new_syms) // 18
                new_syms += struct.pack("<II", 0, off) + struct.pack("<IhHBB", 0, 0, 0x20, 2, 0)
                strtab += strtab_bytes
                remap[i] = new_index
        i += 1 + naux

    for s in range(nsec):
        h = 20 + 40 * s
        rptr = struct.unpack_from("<I", body, h + 24)[0]; nrel = struct.unpack_from("<H", body, h + 32)[0]
        for r in range(nrel):
            o = rptr + 10 * r; si = struct.unpack_from("<I", body, o + 4)[0]
            if si in remap: struct.pack_into("<I", body, o + 4, remap[si])
    struct.pack_into("<I", body, 12, nsym + len(new_syms) // 18)
    struct.pack_into("<I", strtab, 0, len(strtab))
    open(p, "wb").write(bytes(body) + bytes(new_syms) + bytes(strtab))
    print("%-40s removed %d of %d" % (obj, len(remap), len(syms)))
open(pairs_out, "w").write("".join("%s -> %s\n" % p for p in pairs))
print("pairs", len(pairs))
