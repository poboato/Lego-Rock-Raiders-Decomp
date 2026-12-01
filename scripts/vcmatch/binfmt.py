"""Minimal readers for i386 COFF objects (MSVC .obj / mingw .o) and PE images.

Only what the comparer needs: per-section raw bytes and relocations, the symbol
table, and for the exe its sections and import address table.
"""
import struct

REL_I386_DIR32 = 0x0006
REL_I386_DIR32NB = 0x0007
REL_I386_REL32 = 0x0014

IMAGE_SCN_CNT_CODE = 0x00000020
IMAGE_SCN_CNT_UNINITIALIZED_DATA = 0x00000080
IMAGE_SCN_LNK_COMDAT = 0x00001000


class Section:
    __slots__ = ("index", "name", "data", "relocs", "flags", "size")

    def __init__(self, index, name, data, relocs, flags, size):
        self.index = index
        self.name = name
        self.data = data
        self.relocs = relocs  # list of (offset, symbol_index, type)
        self.flags = flags
        self.size = size


class Symbol:
    __slots__ = ("index", "name", "value", "section", "type", "storage")

    def __init__(self, index, name, value, section, type_, storage):
        self.index = index
        self.name = name
        self.value = value
        self.section = section  # 1-based section number; 0 = undefined, <0 = special
        self.type = type_
        self.storage = storage

    @property
    def is_function(self):
        return (self.type >> 4) == 2


class Coff:
    def __init__(self, path):
        d = open(path, "rb").read()
        machine, nsec, _, symptr, nsym, optsz, _ = struct.unpack_from("<HHIIIHH", d, 0)
        if machine != 0x14C:
            raise ValueError("%s: not an i386 COFF object (machine %#x)" % (path, machine))
        strtab_off = symptr + nsym * 18
        self._strtab = d[strtab_off:]

        self.sections = [None]  # 1-based
        off = 20 + optsz
        for i in range(nsec):
            raw = d[off:off + 40]
            name = self._name(raw[:8], allow_slash=True)
            (vsize, vaddr, rawsize, rawptr, relptr, _lnptr, nrel, _nln, flags) = struct.unpack_from("<IIIIIIHHI", raw, 8)
            data = d[rawptr:rawptr + rawsize] if rawptr else b"\0" * rawsize
            relocs = []
            for r in range(nrel):
                va, si, ty = struct.unpack_from("<IIH", d, relptr + r * 10)
                relocs.append((va, si, ty))
            self.sections.append(Section(i + 1, name, data, relocs, flags, rawsize))
            off += 40

        self.symbols = {}
        i = 0
        while i < nsym:
            o = symptr + i * 18
            raw = d[o:o + 18]
            value, secnum, type_, storage, naux = struct.unpack_from("<IhHBB", raw, 8)
            self.symbols[i] = Symbol(i, self._name(raw[:8]), value, secnum, type_, storage)
            i += 1 + naux

    def _name(self, raw8, allow_slash=False):
        if raw8[:4] == b"\0\0\0\0":
            off = struct.unpack_from("<I", raw8, 4)[0]
            return self._cstr(self._strtab, off)
        if allow_slash and raw8[:1] == b"/":
            return self._cstr(self._strtab, int(raw8[1:].rstrip(b"\0").decode()))
        return raw8.rstrip(b"\0").decode("latin-1")

    @staticmethod
    def _cstr(buf, off):
        end = buf.index(b"\0", off)
        return buf[off:end].decode("latin-1")

    def defined_functions(self, packed=False):
        """Yield code symbols that define functions, including packed .text symbols.

        MSVC libraries may place several functions in one section.  The caller must
        use function_extent() rather than treating the entire section as one body.
        """
        for s in self.symbols.values():
            if s.section <= 0 or not (s.storage == 2 or s.storage == 3):
                continue
            sec = self.sections[s.section]
            if not (sec.flags & IMAGE_SCN_CNT_CODE):
                continue
            if (s.name.startswith(".") or s.name == sec.name
                    or (s.name.startswith("__NLG_") and packed and not s.is_function)
                    or (s.value != 0 and not packed)):
                continue
            yield s, sec

    def function_extent(self, sym, sec):
        """Return [start, end) for a code symbol, bounded by the next code symbol."""
        end = len(sec.data)
        functions = [other for other in self.symbols.values()
                     if other.section == sym.section
                     and (other.storage == 2 or other.is_function)
                     and not (other.name == "___from_strstr_to_strchr" and not other.is_function)
                     and not other.name.startswith(".")
                     and (not other.name.startswith("__NLG_") or other.is_function)]
        # Preserve the historical whole-section treatment for the overwhelmingly
        # common one-function COMDATs.  Extra external labels in those sections
        # (notably VC5's __NLG_* labels) are not independent function bodies.
        if len(functions) <= 1:
            return sym.value, end
        for other in self.symbols.values():
            if (other.section == sym.section and other.value > sym.value
                    and (other.storage == 2 or other.is_function)
                     and not (other.name == "___from_strstr_to_strchr" and not other.is_function)
                    and not other.name.startswith(".")
                    and (not other.name.startswith("__NLG_") or other.is_function)):
                end = min(end, other.value)
        return sym.value, end


class PE:
    def __init__(self, path):
        d = self.data = open(path, "rb").read()
        pe = struct.unpack_from("<I", d, 0x3C)[0]
        nsec = struct.unpack_from("<H", d, pe + 6)[0]
        optsz = struct.unpack_from("<H", d, pe + 20)[0]
        opt = pe + 24
        self.image_base = struct.unpack_from("<I", d, opt + 28)[0]
        self.sections = []
        off = opt + optsz
        for _ in range(nsec):
            name = d[off:off + 8].rstrip(b"\0").decode("latin-1")
            vsize, vaddr, rawsize, rawptr = struct.unpack_from("<IIII", d, off + 8)
            self.sections.append((name, vaddr, max(vsize, rawsize), rawptr, rawsize))
            off += 40
        imp_rva = struct.unpack_from("<I", d, opt + 104)[0]
        self.imports = {}  # IAT VA -> "dll!name"
        if imp_rva:
            o = self.rva_to_off(imp_rva)
            while True:
                olt, _, _, name_rva, iat = struct.unpack_from("<IIIII", d, o)
                if not name_rva:
                    break
                dll = self._cstr(self.rva_to_off(name_rva))
                thunk = olt or iat
                k = 0
                while True:
                    ent = struct.unpack_from("<I", d, self.rva_to_off(thunk) + k * 4)[0]
                    if not ent:
                        break
                    if ent & 0x80000000:
                        fn = "#%d" % (ent & 0xFFFF)
                    else:
                        fn = self._cstr(self.rva_to_off(ent) + 2)
                    self.imports[self.image_base + iat + k * 4] = "%s!%s" % (dll.lower(), fn)
                    k += 1
                o += 20

    def _cstr(self, off):
        end = self.data.index(b"\0", off)
        return self.data[off:end].decode("latin-1")

    def rva_to_off(self, rva):
        for _, va, vs, rp, rs in self.sections:
            if va <= rva < va + vs:
                if rva - va >= rs:
                    return None
                return rp + rva - va
        return None

    def zero_fill(self, va, n):
        """True if [va, va+n) lies past a section's raw data but inside its virtual size
        (memory the loader zero-fills: .bss, the tail of .data)."""
        rva = va - self.image_base
        for _, sva, vs, rp, rs in self.sections:
            if sva <= rva and rva + n <= sva + vs:
                return rva - sva >= rs
        return False

    def read(self, va, n):
        off = self.rva_to_off(va - self.image_base)
        if off is None:
            return None
        return self.data[off:off + n]
