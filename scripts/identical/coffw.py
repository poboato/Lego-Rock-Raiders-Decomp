"""COFF object reader/writer and LIB archive member access."""
import struct

LNK_REMOVE = 0x00000800
LNK_COMDAT = 0x00001000
ALIGN_MASK = 0x00F00000
CNT_CODE = 0x00000020
CNT_UNINIT = 0x00000080

class Sec:
    def __init__(self, name8, vsize, vaddr, rawsize, data, relocs, flags):
        self.name8 = name8
        self.vsize, self.vaddr = vsize, vaddr
        self.rawsize = rawsize
        self.data = bytearray(data) if data is not None else None
        self.relocs = relocs
        self.flags = flags

class Obj:
    def __init__(self, blob, path="?"):
        d = bytes(blob)
        self.path = path
        (self.machine, nsec, self.timestamp, symptr, nsym, optsz, self.chars) = struct.unpack_from("<HHIIIHH", d, 0)
        assert self.machine == 0x14C, path
        self.opt = d[20:20 + optsz]
        self.secs = [None]
        for i in range(nsec):
            o = 20 + optsz + 40 * i
            name8 = d[o:o + 8]
            vsize, vaddr, rawsize, rawptr, relptr, _ln, nrel, _nln, flags = struct.unpack_from("<IIIIIIHHI", d, o + 8)
            data = d[rawptr:rawptr + rawsize] if (rawptr and not flags & CNT_UNINIT) else None
            rel = [list(struct.unpack_from("<IIH", d, relptr + 10 * k)) for k in range(nrel)]
            self.secs.append(Sec(name8, vsize, vaddr, rawsize, data, rel, flags))
        self.symraw = [d[symptr + 18 * k: symptr + 18 * k + 18] for k in range(nsym)]
        self.strtab = bytearray(d[symptr + 18 * nsym:]) if symptr else bytearray(b"\4\0\0\0")
        if len(self.strtab) < 4:
            self.strtab = bytearray(b"\4\0\0\0")

    def _name(self, raw8):
        if raw8[:4] == b"\0\0\0\0":
            off = struct.unpack_from("<I", raw8, 4)[0]
            return self.strtab[off:self.strtab.index(b"\0", off)].decode("latin-1")
        return raw8.rstrip(b"\0").decode("latin-1")

    def secname(self, i):
        n = self.secs[i].name8.rstrip(b"\0").decode("latin-1")
        if n.startswith("/"):
            off = int(n[1:]); n = self.strtab[off:self.strtab.index(b"\0", off)].decode("latin-1")
        return n

    def symbols(self):
        ""
        k = 0
        while k < len(self.symraw):
            r = self.symraw[k]
            value, sec, typ, stor, naux = struct.unpack_from("<IhHBB", r, 8)
            yield k, self._name(r[:8]), value, sec, typ, stor, naux
            k += 1 + naux

    def sym(self, k):
        r = self.symraw[k]
        value, sec, typ, stor, naux = struct.unpack_from("<IhHBB", r, 8)
        return self._name(r[:8]), value, sec, typ, stor

    def add_symbol(self, name, value, section, typ=0, storage=2):
        nb = name.encode("latin-1")
        if len(nb) <= 8:
            raw8 = nb.ljust(8, b"\0")
        else:
            off = len(self.strtab); self.strtab += nb + b"\0"
            struct.pack_into("<I", self.strtab, 0, len(self.strtab))
            raw8 = b"\0\0\0\0" + struct.pack("<I", off)
        self.symraw.append(raw8 + struct.pack("<IhHBB", value & 0xffffffff, section, typ, storage, 0))
        return len(self.symraw) - 1

    def write(self):
        nsec = len(self.secs) - 1
        hdr_end = 20 + len(self.opt) + 40 * nsec
        body = bytearray(); hdrs = bytearray()
        pos = hdr_end
        for s in self.secs[1:]:
            rawptr = relptr = 0
            raw = b""
            if s.data is not None and len(s.data):
                rawptr = pos; raw = bytes(s.data); pos += len(raw)
            rl = b"".join(struct.pack("<IIH", o, si, t) for o, si, t in s.relocs)
            nrel = len(s.relocs)
            flags = s.flags
            if nrel > 0xffff:
                raise ValueError("too many relocs")
            if rl:
                relptr = pos; pos += len(rl)
            body += raw + rl
            rawsize = len(raw) if s.data is not None else s.rawsize
            hdrs += s.name8 + struct.pack("<IIIIIIHHI", s.vsize, s.vaddr, rawsize, rawptr, relptr, 0, nrel, 0, flags)
        symptr = pos
        struct.pack_into("<I", self.strtab, 0, len(self.strtab))
        head = struct.pack("<HHIIIHH", self.machine, nsec, self.timestamp, symptr, len(self.symraw), len(self.opt), self.chars)
        return bytes(head + self.opt + hdrs + body + b"".join(self.symraw) + self.strtab)

def lib_members(path):
    ""
    d = open(path, "rb").read()
    assert d[:8] == b"!<arch>\n"
    p = 8; longnames = b""; out = []
    while p + 60 <= len(d):
        h = d[p:p + 60]; name = h[:16].decode("latin-1").rstrip(); size = int(h[48:58].decode().strip())
        data = d[p + 60:p + 60 + size]
        if name == "//":
            longnames = data
        elif name != "/":
            if name.startswith("/") and name[1:].isdigit():
                off = int(name[1:]); end = longnames.find(b"\0", off)
                end2 = longnames.find(b"\n", off)
                end = min(x for x in (end, end2, len(longnames)) if x >= 0)
                name = longnames[off:end].decode("latin-1")
            name = name.rstrip("/")
            if data[:2] == b"\x4c\x01":
                out.append((name, data))
        p += 60 + size + (size & 1)
    return out

def write_lib(members, date=0):
    ""
    def hdr(name, size):
        return (name.ljust(16).encode() + str(date).ljust(12).encode() + b"".ljust(6) + b"".ljust(6) +
                b"0".ljust(8) + str(size).ljust(10).encode() + b"`\n")
    syms = []
    for i, (n, b) in enumerate(members):
        o = Obj(b, n)
        for k, nm, val, sec, typ, st, na in o.symbols():
            if st == 2 and sec > 0:
                syms.append((nm.encode("latin-1"), i))
    m = len(members)
    names_blob = b"".join(s + b"\0" for s, _ in syms)
    first_size = 4 + 4 * len(syms) + len(names_blob)
    srt = sorted(syms, key=lambda x: x[0])
    second_size = 4 + 4 * m + 4 + 2 * len(syms) + sum(len(s) + 1 for s, _ in srt)
    pos = 8 + 60 + first_size + (first_size & 1) + 60 + second_size + (second_size & 1)
    offs = []
    for n, b in members:
        offs.append(pos); pos += 60 + len(b) + (len(b) & 1)
    first = struct.pack(">I", len(syms)) + b"".join(struct.pack(">I", offs[i]) for _, i in syms) + names_blob
    second = (struct.pack("<I", m) + b"".join(struct.pack("<I", o) for o in offs) + struct.pack("<I", len(syms)) +
              b"".join(struct.pack("<H", i + 1) for _, i in srt) + b"".join(s + b"\0" for s, _ in srt))
    out = bytearray(b"!<arch>\n")
    for name, body in (("/", first), ("/", second)):
        out += hdr(name, len(body)) + body
        if len(body) & 1: out += b"\n"
    for n, b in members:
        out += hdr(n + "/", len(b)) + b
        if len(b) & 1: out += b"\n"
    return bytes(out)
