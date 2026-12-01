"""Rewrite the objects for their disc addresses, generate filler/data/import-order objects, VC5 LINK."""
import json, os, struct, subprocess, sys, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import coffw, place

HERE = place.ARR
OUT = os.path.join(HERE, "out")
MAIN = place.MAIN
VC = MAIN + "/tools/msvc/msvc5"
ALIGN1 = 0x00100000

IMPORT_LIBS = [os.path.join(HERE, "out", "implib", n + ".LIB") for n in
               ("KERNEL32", "OLE32", "D3DRM", "DDRAW", "WINMM", "AVIFIL32", "DINPUT", "DSOUND", "USER32", "GDI32", "ADVAPI32")]

def u32(b, o): return struct.unpack_from("<I", b, o)[0]

def main():
    os.makedirs(OUT + "/objs", exist_ok=True)
    d, secs = place.stock_pe()
    tva, tvs, text = secs[".text"]; text = text[:tvs]
    items = json.load(open(HERE + "/placement.json"))
    gaps = json.load(open(HERE + "/gaps.json"))

    sect = [(va, vs, raw) for va, vs, raw in secs.values()]
    def stock_at(va, n):
        for sva, svs, raw in sect:
            if sva <= va < sva + max(svs, len(raw)):
                b = raw[va - sva:va - sva + n]
                return b + b"\0" * (n - len(b))
        raise SystemExit("address %x outside the stock image" % va)
    rva_, rvs_, _ = secs[".rdata"]; dva_, dvs_, draw_ = secs[".data"]
    def group_for(addr, uninit):
        if rva_ <= addr < rva_ + rvs_: return b".rdata\0\0"
        if dva_ <= addr < dva_ + len(draw_) and not uninit: return b".data\0\0\0"
        if dva_ <= addr < dva_ + dvs_: return b".bss\0\0\0\0" if uninit or addr >= dva_ + len(draw_) else b".data\0\0\0"
        return None

    objs = collections.OrderedDict()
    for p in items:
        key = p["file"] or ("LIBC:" + p["member"])
        objs.setdefault(key, {})[p["sec"]] = p["addr"]

    XD = os.path.join(place.MAIN, "build", "identical", "data")
    import glob as _g, re as _re
    def _latest(pattern):
        fs = _g.glob(os.path.join(XD, pattern))
        return max(fs, key=lambda f: int((_re.findall(r"(\d+)", os.path.basename(f)) or ["0"])[-1])) if fs else None
    PLACEMENTS = _latest("placements*.json"); ALIASES = _latest("*aliases_v*.txt")
    use_data = bool(PLACEMENTS) and True
    data_rejects = []; data_overlaps = 0; expect = {}; data_stale = []; srctu = set()
    common_secs = {}
    aliases = {}
    if use_data:
        for e in json.load(open(PLACEMENTS)):
            if e["src"].startswith("LIBC:"): key = "LIBC:" + e["src"][5:].lower()
            elif e.get("kind") == "source-tu" or not os.path.exists(os.path.join(place.OBJDIR, e["src"])):
                key = os.path.join(XD, e["src"])
            else: key = os.path.join(place.OBJDIR, e["src"])
            if e["section"] in objs.get(key, {}):
                data_stale.append((os.path.basename(key), e["section"])); continue
            objs.setdefault(key, {})[e["section"]] = e["stock"]
            expect[(key, e["section"])] = (e.get("name"), e.get("size"))
            if e.get("kind") == "source-tu": srctu.add((key, e["section"]))
        objs[os.path.join(XD, "stockdata.obj")] = {}
        objs[os.path.join(XD, "guidblock.obj")] = {}
        if ALIASES:
            for l in open(ALIASES):
                if " -> " in l:
                    a_, b_ = l.strip().split(" -> ", 1); aliases[a_] = b_

    loaded = {}
    for key in objs:
        if key.startswith("LIBC:"):
            loaded[key] = coffw.Obj(place.LIBC[key[5:]], key)
        else:
            loaded[key] = coffw.Obj(open(key, "rb").read(), key)
    if use_data:
        o = loaded[os.path.join(XD, "stockdata.obj")]; kept = objs[os.path.join(XD, "stockdata.obj")]
        for k, nm, val, sec, typ, st, na in o.symbols():
            if st == 2 and sec > 0 and nm.startswith("$sdd_"): kept[sec] = int(nm[5:], 16) - val
        o = loaded[os.path.join(XD, "guidblock.obj")]
        for si in range(1, len(o.secs)):
            if o.secname(si) == ".rdata" and len(o.secs[si].data or b"") == 6656: objs[os.path.join(XD, "guidblock.obj")][si] = 0x49f158

        for (key, si), (ename, esize) in expect.items():
            if key not in loaded or si not in objs[key]: continue
            o = loaded[key]
            bad = si >= len(o.secs) or (o.secs[si].flags & coffw.CNT_CODE and (key, si) not in srctu)
            if not bad:
                s_ = o.secs[si]; n_ = s_.rawsize if s_.data is None else len(s_.data)
                nm_ = o.secname(si)
                bad = (esize is not None and n_ != esize) or (ename and nm_ != ename)
            if bad:
                data_stale.append((os.path.basename(key), si)); del objs[key][si]

        if True:
            cj = os.path.join(XD, "work", "data", "libc_common_addr.json")
            caddr = {n: int(e["stock_addr"], 16) for n, e in json.load(open(cj)).items()} if os.path.exists(cj) else {}
            owners = {}
            for key in objs:
                if not key.startswith("LIBC:"): continue
                for k, nm, val, sec, typ, st, na in loaded[key].symbols():
                    if st == 2 and sec == 0 and val > 0 and val >= owners.get(nm, (None, None, 0))[2]: owners[nm] = (key, k, val)
            for key, kept in objs.items():
                if not key.startswith("LIBC:"): continue
                o = loaded[key]
                for si, addr in kept.items():
                    s_ = o.secs[si]
                    if s_.flags & coffw.CNT_CODE or s_.data is None: continue
                    for off, symi, typ in s_.relocs:
                        nm = o.sym(symi)[0]
                        if typ == 6 and nm in owners and nm not in caddr:
                            caddr[nm] = (u32(stock_at(addr + off, 4), 0) - u32(s_.data, off)) & 0xffffffff
            conv = sorted((caddr[nm], nm, key, k, size) for nm, (key, k, size) in owners.items()
                          if nm in caddr and caddr[nm] >= dva_ + len(draw_) and group_for(caddr[nm], True) == b".bss\0\0\0\0")
            prev_end = None
            for addr, nm, key, k, size in conv:
                al = min(32, 1 << (size.bit_length() - 1)); pad = 0
                if prev_end is not None and 0 < addr - prev_end < al and addr % al == 0: pad = addr - prev_end
                prev_end = addr + size
                o = loaded[key]
                o.secs.append(coffw.Sec(b".bss\0\0\0\0", 0, 0, pad + size, None, [], 0xC0000080 | ALIGN1))
                si = len(o.secs) - 1
                o.symraw.append(b".bss\0\0\0\0" + struct.pack("<IhHBB", 0, si, 0, 3, 1))
                o.symraw.append(struct.pack("<IHHIHB", pad + size, 0, 0, 0, 0, 0) + b"\0\0\0")
                r_ = bytearray(o.symraw[k]); struct.pack_into("<Ih", r_, 8, pad, si); o.symraw[k] = bytes(r_)
                objs[key][si] = addr - pad; common_secs[(key, si)] = pad

        if True:
            want = {}
            for mod, fl in json.load(open(os.path.join(place.MAIN, "tables", "unused-globals.json"))).items():
                if mod.startswith("_"): continue
                for f_ in fl: want[f_["name"]] = (mod.rsplit(".", 1)[0].replace("/", "_") + ".obj", int(f_["addr"], 16), f_["size"])
            got = set()
            for key in list(objs):
                if key.startswith("LIBC:") or os.path.dirname(key) == XD: continue
                o = loaded[key]
                for k, nm, val, sec, typ, st, na in o.symbols():
                    m_ = nm[1:].split("@")[0] if nm.startswith("?") else nm.lstrip("_")
                    if st == 2 and sec > 0 and m_ in want and os.path.basename(key) == want[m_][0]:
                        s_ = o.secs[sec]
                        if val == 0 and (s_.rawsize if s_.data is None else len(s_.data)) == want[m_][2]:
                            objs[key][sec] = want[m_][1]; got.add(m_)
            if set(want) - got: raise SystemExit("unused globals: not found as a section of its own: %s" % sorted(set(want) - got)[:10])

        if True:
            sdk = os.path.join(XD, "stockdata.obj"); sdo = loaded[sdk]
            sdpieces = [(a_, len(sdo.secs[s3].data)) for s3, a_ in objs[sdk].items() if sdo.secs[s3].data is not None and not sdo.secs[s3].flags & coffw.CNT_CODE]
            for key in list(objs):
                if not key.startswith("LIBC:"): continue
                o = loaded[key]; kept = objs[key]
                for si in range(1, len(o.secs)):
                    s_ = o.secs[si]
                    if si in kept or not o.secname(si).startswith(".CRT$X") or s_.data is None or len(s_.data) != 4 or len(s_.relocs) != 1: continue
                    off, symi, typ = s_.relocs[0]; nm, val, sec, styp, st = o.sym(symi)
                    if typ != 6 or sec <= 0 or sec not in kept: continue
                    tgt = (kept[sec] + val + u32(s_.data, 0)) & 0xffffffff
                    at = [a_ + q for a_, n_ in sdpieces for q in range(0, n_ - 3, 4) if u32(stock_at(a_ + q, 4), 0) == tgt]
                    if len(at) == 1: kept[si] = at[0]

        if True:
            sdk = os.path.join(XD, "stockdata.obj"); sdo = loaded[sdk]
            sdp = {s3: (a_, len(sdo.secs[s3].data)) for s3, a_ in objs[sdk].items()
                   if sdo.secs[s3].data is not None and not sdo.secs[s3].flags & coffw.CNT_CODE}
            cand = {}
            symat = {}
            for key, kept in objs.items():
                for k, nm, val, sec, typ, st, na in loaded[key].symbols():
                    if st == 2 and sec > 0 and sec in kept: symat.setdefault(nm, kept[sec] + val)
            for key in list(objs):
                if not key.startswith("LIBC:"): continue
                o = loaded[key]
                for si in range(1, len(o.secs)):
                    s_ = o.secs[si]; nm_ = o.secname(si)
                    if si in objs[key] or s_.data is None or s_.flags & coffw.CNT_CODE or nm_.startswith(".debug") or nm_ == ".drectve": continue
                    L = len(s_.data); m_ = bytearray(L); fields = []
                    for off, symi, typ in s_.relocs:
                        tn, tv, tsec, _, tst = o.sym(symi)
                        tgt = (objs[key][tsec] + tv) if tsec > 0 and tsec in objs[key] else symat.get(tn) if tst == 2 else None
                        if typ == 6 and tgt is not None: fields.append((off, (tgt + u32(s_.data, off)) & 0xffffffff)); continue
                        for q in range(4):
                            if off + q < L: m_[off + q] = 1
                    if not fields and not any(s_.data[i] and not m_[i] for i in range(L)): continue
                    ab = (s_.flags & coffw.ALIGN_MASK) >> 20; al = 1 << (ab - 1) if ab else 1
                    for off, v in fields:
                        for q in range(4): m_[off + q] = 1
                    hits = [(s3, st) for s3, (a_, n_) in sdp.items() for st in range(a_, a_ + n_ - L + 1)
                            if st % al == 0 and all(m_[i] or s_.data[i] == b_ for i, b_ in enumerate(stock_at(st, L)))
                            and all(u32(stock_at(st + off, 4), 0) == v for off, v in fields)]
                    if len(hits) == 1: cand.setdefault(hits[0][0], []).append((hits[0][1], L, al, key, si))

            seen = {(k_, si_) for lst_ in cand.values() for _, _, _, k_, si_ in lst_}
            for key in list(objs):
                if os.path.dirname(key) == XD: continue
                o = loaded[key]
                for si, P0 in list(objs[key].items()):
                    s_ = o.secs[si]
                    if s_.data is None: continue
                    for off, symi, typ in s_.relocs:
                        nm, val, sec, styp, st = o.sym(symi)
                        if sec <= 0 or sec in objs[key] or (key, sec) in seen or typ not in (6, 0x14): continue
                        ts = o.secs[sec]; tn = o.secname(sec)
                        if ts.data is None or ts.flags & coffw.CNT_CODE or tn.startswith(".debug") or tn == ".drectve": continue
                        P = P0 + off; A = u32(s_.data, off)
                        T = u32(stock_at(P, 4), 0) if typ == 6 else (P + 4 + u32(stock_at(P, 4), 0)) & 0xffffffff
                        st0 = (T - val - (A if typ == 6 else 0)) & 0xffffffff; L = len(ts.data)
                        home = [s3 for s3, (a_, n_) in sdp.items() if a_ <= st0 and st0 + L <= a_ + n_]
                        if len(home) != 1: continue
                        m_ = set(o2 + q for o2, _, _ in ts.relocs for q in range(4))
                        if all(i in m_ or ts.data[i] == b_ for i, b_ in enumerate(stock_at(st0, L))):
                            ab = (ts.flags & coffw.ALIGN_MASK) >> 20
                            cand.setdefault(home[0], []).append((st0, L, 1 << (ab - 1) if ab else 1, key, sec)); seen.add((key, sec))
            for s3, lst in cand.items():
                a_, n_ = sdp[s3]; lst.sort(); cur = a_; ok = True
                for st, L, al, key, si in lst:
                    if st < cur or (st > cur and (st - cur >= al or any(stock_at(cur, st - cur)))): ok = False; break
                    cur = st + L
                if ok and cur != a_ + n_:
                    nxt = [loaded[k_].secs[q_].flags for k_, kp in objs.items() for q_, ad in kp.items() if ad == a_ + n_ and k_ != sdk]
                    ab = (nxt[0] & coffw.ALIGN_MASK) >> 20 if nxt else 0
                    ok = bool(ab) and (a_ + n_) % (1 << (ab - 1)) == 0 and a_ + n_ - cur < (1 << (ab - 1)) and not any(stock_at(cur, a_ + n_ - cur))
                if not ok: continue
                del objs[sdk][s3]
                for st, L, al, key, si in lst: objs[key][si] = st

        occ = []
        for key, kept in objs.items():
            o = loaded[key]
            for si, addr in sorted(kept.items(), key=lambda x: x[1]):
                s_ = o.secs[si]
                if s_.flags & coffw.CNT_CODE: continue
                n_ = s_.rawsize if s_.data is None else len(s_.data)
                if any(a0 < addr + n_ and addr < a1 for a0, a1 in occ):
                    del kept[si]; data_overlaps += 1; continue
                occ.append((addr, addr + n_))

        for key, kept in objs.items():
            o = loaded[key]
            for si, addr in list(kept.items()):
                s_ = o.secs[si]
                if s_.flags & coffw.CNT_CODE and not key.endswith("stockdata.obj") and (key, si) not in srctu: continue
                n_ = s_.rawsize if s_.data is None else len(s_.data)
                want = stock_at(addr, n_)
                if s_.data is None:
                    ok = not any(want) and group_for(addr, True) is not None
                else:
                    m_ = bytearray(n_)
                    for off, _, _ in s_.relocs:
                        for q in range(4):
                            if off + q < n_: m_[off + q] = 1
                    ok = (group_for(addr, False) is not None or s_.flags & coffw.CNT_CODE) and all(m_[i] or s_.data[i] == want[i] for i in range(n_))
                    if ok and not s_.flags & coffw.CNT_CODE:
                        for off, _, t_ in s_.relocs:
                            v_ = int.from_bytes(want[off:off + 4], "little")
                            if t_ == 6 and not (0x400000 <= v_ < 0x780000):
                                ok = False; break
                if not ok:
                    data_rejects.append((os.path.basename(key), si, hex(addr))); del kept[si]

        _dva, _dvs, _draw = secs[".data"]
        lastnz = max(i for i in range(len(_draw)) if _draw[i]) + _dva
        tail = []
        for key, kept in objs.items():
            for si, addr in kept.items():
                s_ = loaded[key].secs[si]
                if s_.data is not None and not s_.flags & coffw.CNT_CODE and _dva <= addr < _dva + _dvs:
                    if addr > lastnz and not any(s_.data) and not s_.relocs:
                        tail.append((key, si))
                if s_.data is None and _dva <= addr < _dva + _dvs and addr + s_.rawsize > _dva + _dvs:
                    s_.rawsize = _dva + _dvs - addr
        for key, si in tail:
            s_ = loaded[key].secs[si]; s_.rawsize = len(s_.data); s_.data = None
            s_.flags = (s_.flags & ~0x40) | coffw.CNT_UNINIT

    natural = {}
    if use_data and True:
        sd = os.path.join(XD, "stockdata.obj"); ent = []
        for key, kept in objs.items():
            for si, addr in kept.items():
                s_ = loaded[key].secs[si]
                ent.append((addr, s_.rawsize if s_.data is None else len(s_.data), key, si))
        ent.sort(key=lambda e: e[0])
        for i in range(1, len(ent) - 1):
            a, n, key, si = ent[i]; pa, pn, pk, _ = ent[i - 1]; na, nn, nk, nsi = ent[i + 1]
            if key != sd or nk == sd or pa + pn != a or na != a + n: continue
            s_ = loaded[key].secs[si]; ns = loaded[nk].secs[nsi]
            if s_.flags & coffw.CNT_CODE or ns.flags & coffw.CNT_CODE or (s_.data is not None and any(s_.data)): continue
            ab = (ns.flags & coffw.ALIGN_MASK) >> 20
            if not 1 <= ab <= 6: continue
            al = 1 << (ab - 1)
            if na % al or n >= al: continue
            del objs[sd][si]; natural[(nk, nsi)] = (ns.flags & coffw.ALIGN_MASK, n)

    if use_data and True:
        ent = sorted((addr, (loaded[key].secs[si].rawsize if loaded[key].secs[si].data is None else len(loaded[key].secs[si].data)), key, si)
                     for key, kept in objs.items() for si, addr in kept.items() if not loaded[key].secs[si].flags & coffw.CNT_CODE)
        for i in range(1, len(ent)):
            a, n, key, si = ent[i]; pa, pn, pk, psi = ent[i - 1]; gap = a - (pa + pn)
            if gap <= 0 or (key, si) in natural or (key, si) in common_secs: continue
            ns = loaded[key].secs[si]; ab = (ns.flags & coffw.ALIGN_MASK) >> 20
            if not 1 <= ab <= 6: continue
            al = 1 << (ab - 1)
            if a % al == 0 and gap < al and not any(stock_at(pa + pn, gap)): natural[(key, si)] = (ns.flags & coffw.ALIGN_MASK, gap)

    text_thunks = {}; text_link = []
    if use_data and True:
        sdk = os.path.join(XD, "stockdata.obj"); sdo = loaded[sdk]
        code_at = {addr: (key, si) for key, kept in objs.items() for si, addr in kept.items()
                   if loaded[key].secs[si].flags & coffw.CNT_CODE and key != sdk}
        for s3, a_ in sorted(objs[sdk].items(), key=lambda x: x[1]):
            s_ = sdo.secs[s3]
            if not s_.flags & coffw.CNT_CODE: continue
            b_ = bytes(s_.data); n_ = len(b_); k_ = 0; th = []
            while b_[k_:k_ + 2] == b"\xff\x25" and k_ + 6 <= n_: th.append((a_ + k_, u32(b_, k_ + 2))); k_ += 6
            pad = n_ - k_
            if set(b_[k_:]) - {0xCC}: continue
            nx = code_at.get(a_ + n_)
            if pad:
                if not nx: continue
                ns = loaded[nx[0]].secs[nx[1]]; ab = (ns.flags & coffw.ALIGN_MASK) >> 20
                if not 1 <= ab <= 6 or (a_ + n_) % (1 << (ab - 1)) or pad >= (1 << (ab - 1)): continue
                natural[nx] = (ns.flags & coffw.ALIGN_MASK, 0)
            del objs[sdk][s3]; text_link.append((a_, n_))
            for ta, iat in th: text_thunks[ta] = iat

    gaddr = {}; dup = []; owner = {}
    for key, o in loaded.items():
        kept = objs[key]
        for k, nm, val, sec, typ, st, na in o.symbols():
            if st == 2 and sec > 0 and sec in kept:
                a = kept[sec] + val
                if nm in gaddr and gaddr[nm] != a: dup.append((nm, hex(gaddr[nm]), hex(a)))
                gaddr.setdefault(nm, a); owner.setdefault(nm, (key, k))
            elif st == 2 and sec == -1:
                if any(True for _ in kept): gaddr.setdefault(nm, val)

    for key, o in loaded.items():
        kept = objs[key]
        for k, nm, val, sec, typ, st, na in list(o.symbols()):
            if st == 2 and sec > 0 and sec in kept and owner.get(nm) != (key, k):
                r = bytearray(o.symraw[k]); r[16] = 3; o.symraw[k] = bytes(r)

    imps_json = json.load(open(os.path.join(HERE, "stock_imports.json")))
    iat_name = {}
    for x in imps_json:
        for f in x["fns"]:
            iat_name[f["iat"]] = f.get("name") or {"DSOUND.dll": "DirectSoundCreate"}.get(x["dll"])
    thunks = {}
    a = 0x49b6b0
    while text[a - tva:a - tva + 2] == b"\xff\x25":
        thunks[a] = iat_name[u32(text, a - tva + 2)]; a += 6
    thunk_end = a
    for ta, iat in text_thunks.items(): thunks[ta] = iat_name[iat]
    thunk_sym = {}
    _dva, _dvs, _draw = secs[".data"]
    data_init_end = max([kept[si] + len(loaded[k].secs[si].data) for k, kept in objs.items() for si in kept
                         if loaded[k].secs[si].data is not None and not loaded[k].secs[si].flags & coffw.CNT_CODE
                         and _dva <= kept[si] < _dva + _dvs] or [_dva + len(_draw)])
    absfields = []; secname = {}; pending = []; retargets = []
    stats = collections.Counter(); order = []; objfiles = []; imps = set(); absnames = collections.Counter()
    for n, (key, o) in enumerate(loaded.items()):
        kept = objs[key]
        for si in range(1, len(o.secs)):
            s = o.secs[si]
            if si not in kept:
                s.flags = (s.flags | coffw.LNK_REMOVE) & ~coffw.LNK_COMDAT; s.relocs = []; continue
            P0 = kept[si]
            newrel = []
            for off, symi, typ in s.relocs:
                P = P0 + off
                nm, val, sec, styp, st = o.sym(symi)
                A = u32(s.data, off)
                if typ == 6:
                    T = u32(stock_at(P, 4), 0)
                elif typ == 0x14:
                    T = (P + 4 + u32(stock_at(P, 4), 0)) & 0xffffffff
                else:
                    raise SystemExit("unexpected reloc type %#x in %s sec %d" % (typ, key, si))
                if sec == -1:
                    sa = val
                elif sec > 0 and sec in kept:
                    sa = kept[sec] + val
                elif st == 2 and nm in gaddr:
                    sa = gaddr[nm]
                elif nm.startswith("__imp_"):
                    sa = None
                else:
                    sa = -1
                if sa == -1 and st == 2 and sec == 0 and aliases.get(nm) in gaddr and \
                        (gaddr[aliases[nm]] + A) & 0xffffffff == T:

                    tgt = aliases[nm]; r_ = bytearray(o.symraw[symi])
                    r_[0:8] = b"\0\0\0\0" + struct.pack("<I", len(o.strtab)); o.strtab += tgt.encode("latin-1") + b"\0"
                    o.symraw[symi] = bytes(r_); nm = tgt; sa = gaddr[tgt]; stats["alias"] += 1
                if sa == -1 and T in thunks and st == 2 and nm[1:].split("@")[0] == thunks[T]:
                    newrel.append([off, symi, typ]); thunk_sym[T] = nm; stats["thunk"] += 1; continue
                if sa is None:
                    newrel.append([off, symi, typ]); imps.add(nm); stats["import"] += 1; continue
                if sa >= 0 and (sa + A) & 0xffffffff == T:
                    newrel.append([off, symi, typ]); stats["symbolic"] += 1; continue
                if sa >= 0:
                    stats["mismatch->absolute"] += 1
                else:
                    stats["absolute"] += 1; absnames[nm] += 1
                v = T if typ == 6 else (T - (P + 4)) & 0xffffffff
                struct.pack_into("<I", s.data, off, v)
                absfields.append((key, si, off, typ, T, P, nm))
            s.relocs = newrel
            if s.name8.rstrip(b"\0") in (b".text$x",):
                s.name8 = b".text\0\0\0"
            elif not s.flags & coffw.CNT_CODE:
                if s.data is None and P0 < secs[".data"][0] + len(secs[".data"][2]) and P0 < data_init_end and \
                        group_for(P0, False) == b".data\0\0\0":
                    s.data = bytearray(s.rawsize); s.flags = (s.flags & ~coffw.CNT_UNINIT) | 0x40
                s.name8 = group_for(P0, s.data is None)
                base = {b".rdata\0\0": 0x40000040, b".data\0\0\0": 0xC0000040, b".bss\0\0\0\0": 0xC0000080}[s.name8]
                s.flags = (s.flags & (coffw.ALIGN_MASK | coffw.LNK_COMDAT)) | base
            s.flags = (s.flags & ~coffw.ALIGN_MASK) | (natural[(key, si)][0] if (key, si) in natural else ALIGN1) | coffw.LNK_COMDAT
            s.flags &= ~coffw.LNK_REMOVE

        refd = {si2 for ss in o.secs[1:] for _, si2, _ in ss.relocs}
        for k, nm, val, sec, typ, st, na in list(o.symbols()):
            if st == 2 and k in refd and sec > 0 and sec not in kept:

                r = bytearray(o.symraw[k]); struct.pack_into("<Ih", r, 8, 0, 0); o.symraw[k] = bytes(r); continue
            if st in (2, 105) and k not in refd and (sec == 0 or (sec > 0 and sec not in kept)):
                r = bytearray(o.symraw[k])
                if sec == 0: struct.pack_into("<Ih", r, 8, 0, -1)
                r[16] = 3; o.symraw[k] = bytes(r)

        units = []; k = 0
        while k < len(o.symraw):
            na = o.symraw[k][17]; units.append([k, o.symraw[k:k + 1 + na]]); k += 1 + na
        def usec(u): return struct.unpack_from("<h", u[1][0], 12)[0]
        def ustor(u): return u[1][0][16]
        changed = False
        for sec in kept:
            pos = next((i for i, u in enumerate(units) if usec(u) == sec and ustor(u) == 3 and len(u[1]) == 2), None)
            if pos is None: continue
            if pos + 1 < len(units) and usec(units[pos + 1]) == sec: continue
            j = next((i for i, u in enumerate(units) if i != pos and usec(u) == sec and len(u[1]) == 1), None)
            if j is None:
                raw8 = b"\0\0\0\0" + struct.pack("<I", len(o.strtab)); o.strtab += ("__rl_%08x" % kept[sec]).encode() + b"\0"
                units.insert(pos + 1, [None, [raw8 + struct.pack("<IhHBB", 0, sec, 0x20, 2, 0)]])
            else:
                u = units.pop(j); units.insert(pos + 1 if j > pos else pos, u)
            changed = True
        if changed:
            remap = {}; raw = []
            for u in units:
                if u[0] is not None: remap[u[0]] = len(raw)
                raw.extend(u[1])
            for ss in o.secs[1:]:
                ss.relocs = [[a, remap[b], c] for a, b, c in ss.relocs]
            for i in range(len(raw)):
                if raw[i][16] == 105 and raw[i][17]:
                    aux = bytearray(raw[i + 1]); struct.pack_into("<I", aux, 0, remap[struct.unpack_from("<I", aux, 0)[0]]); raw[i + 1] = bytes(aux)
            o.symraw = raw

        first = {}
        prim = list(o.symbols())
        for idx, (k, nm, val, sec, typ, st, na) in enumerate(prim):
            if sec > 0 and sec in kept and st == 3 and val == 0 and na == 1 and nm == o.secname(sec)[:8].rstrip("\0") or \
               (sec > 0 and sec in kept and st == 3 and na == 1 and nm.startswith(".")):

                aux = bytearray(o.symraw[k + 1]); aux[14] = 1; o.symraw[k + 1] = bytes(aux)
                nxt = prim[idx + 1] if idx + 1 < len(prim) else None
                if nxt is None or nxt[3] != sec:
                    raise SystemExit("no COMDAT symbol after section symbol: %s sec %d" % (key, sec))
                first[sec] = nxt
        for sec, (k, nm, val, s_, typ, st, na) in first.items():
            if st == 2 and (nm.startswith("_") or nm.startswith("?")):
                order.append((kept[sec], nm)); secname[(key, sec)] = (nm, val)
            else:
                new = "__rl_%08x" % kept[sec]
                r = bytearray(o.symraw[k])
                nb = new.encode()
                off = len(o.strtab); o.strtab += nb + b"\0"
                r[0:8] = b"\0\0\0\0" + struct.pack("<I", off); r[16] = 2
                o.symraw[k] = bytes(r)
                order.append((kept[sec], new)); secname[(key, sec)] = (new, val)
        missing = set(kept) - set(first)
        if missing:
            raise SystemExit("sections without a section symbol: %s %s" % (key, missing))
        out = os.path.join(OUT, "objs", "%04d_%s" % (n, os.path.basename(key.replace("LIBC:", "libc_"))))
        pending.append((out, o)); objfiles.append(out)
    libsym = {}
    for lib in IMPORT_LIBS:
        for mn, b in coffw.lib_members(lib):
            oo = coffw.Obj(b, mn)
            for k, nm, val, sec, typ, st, na in oo.symbols():
                if st == 2 and sec > 0 and typ == 0x20: libsym[nm[1:].split("@")[0]] = nm

    cover = sorted((objs[k][sec], objs[k][sec] + (len(loaded[k].secs[sec].data) if loaded[k].secs[sec].data is not None
                    else loaded[k].secs[sec].rawsize), nm, objs[k][sec] + val) for (k, sec), (nm, val) in secname.items())
    import bisect as _b
    starts_ = [c[0] for c in cover]
    symcache = {}
    abs_left = []
    for key, si, off, typ, T, P, symnm in absfields:
        if T in thunks:
            o = loaded[key]; s_ = o.secs[si]; nm = libsym[thunks[T]]; k2 = (key, nm)
            if k2 not in symcache: symcache[k2] = o.add_symbol(nm, 0, 0, 0x20, 2)
            struct.pack_into("<I", s_.data, off, 0)
            s_.relocs.append([off, symcache[k2], typ]); stats["thunk_by_address"] += 1; continue
        i = _b.bisect_right(starts_, T) - 1
        if i < 0 or not (cover[i][0] <= T < cover[i][1]):
            abs_left.append(dict(site="0x%x" % P, object=os.path.basename(key), section=si, offset="0x%x" % off,
                                 type="DIR32" if typ == 6 else "REL32", stock_operand="0x%x" % T, symbol=symnm)); continue
        _, end, nm, base = cover[i]; o = loaded[key]; s_ = o.secs[si]
        k2 = (key, nm)
        if k2 not in symcache: symcache[k2] = o.add_symbol(nm, 0, 0, 0x20, 2)
        A = (T - base) & 0xffffffff if typ == 6 else (T - base) & 0xffffffff
        struct.pack_into("<I", s_.data, off, A)
        s_.relocs.append([off, symcache[k2], typ]); stats["by_address"] += 1
        retargets.append([P, T, nm, base, typ, os.path.basename(key)])
    json.dump(retargets, open(OUT + "/retargets.json", "w"))
    json.dump(abs_left, open(OUT + "/absolute_left.json", "w"), indent=0)
    for out, o in pending:
        for ss in o.secs[1:]: ss.relocs.sort()
        open(out, "wb").write(o.write())

    impsym = {}
    for lib in IMPORT_LIBS:
        for mn, b in coffw.lib_members(lib):
            oo = coffw.Obj(b, mn)
            for k, nm, val, sec, typ, st, na in oo.symbols():
                if st == 2 and sec > 0 and nm.startswith("__imp__"): impsym[nm[7:].split("@")[0]] = nm
    io = coffw.Obj(struct.pack("<HHIIIHH", 0x14C, 0, 0, 0, 0, 0, 0)); io.symraw = []; io.strtab = bytearray(b"\4\0\0\0")
    iat_order = []; ilt_order = []; hn_order = []
    for x in imps_json:
        for f in sorted(x["fns"], key=lambda f: f.get("hn", 0)):
            base = f.get("name") or {"DSOUND.dll": "DirectSoundCreate"}[x["dll"]]
            io.add_symbol(impsym[base], 0, 0, 0x20, 2)
        stem = x["dll"].rsplit(".", 1)[0]
        for f in x["fns"]:
            base = f.get("name") or {"DSOUND.dll": "DirectSoundCreate"}[x["dll"]]
            iat_order.append((f["iat"], impsym[base]))
            ilt_order.append((0x400000 + f["ilt"], "__ilt_" + impsym[base][6:]))
            if "hn" in f: hn_order.append((f["hn"], "__hn_" + impsym[base][6:]))
        iat_order.append((0x400000 + x["iat"] + 4 * len(x["fns"]), "__iatnull_" + stem))
        hn_order.append((x["name_rva"], "__dllname_" + stem))
        ilt_order.append((0x400000 + x["ilt"] + 4 * len(x["fns"]), "__iltnull_" + stem))
    iop = os.path.join(OUT, "objs", "0000_imporder.obj"); open(iop, "wb").write(io.write())
    objfiles.insert(0, iop)

    fill = coffw.Obj(struct.pack("<HHIIIHH", 0x14C, 0, 0, 0, 0, 0, 0))
    fill.symraw = []; fill.strtab = bytearray(b"\4\0\0\0")
    fillbytes = 0
    libsym = {}
    for lib in IMPORT_LIBS:
        for mn, b in coffw.lib_members(lib):
            oo = coffw.Obj(b, mn)
            for k, nm, val, sec, typ, st, na in oo.symbols():
                if st == 2 and sec > 0 and typ == 0x20: libsym[nm[1:].split("@")[0]] = nm
    extra_code = sorted([(a_, a_ + n_) for a_, n_ in text_link] + [(kept[si], kept[si] + len(loaded[k].secs[si].data)) for k, kept in objs.items()
                        if (k.endswith("stockdata.obj") or os.path.dirname(k) == XD)
                        for si in kept if loaded[k].secs[si].flags & coffw.CNT_CODE])
    def minus(a, n):
        out = []; cur = a
        for x, y in extra_code:
            if y <= cur or x >= a + n: continue
            if x > cur: out.append((cur, x - cur))
            cur = max(cur, y)
        if cur < a + n: out.append((cur, a + n - cur))
        return out
    newgaps = []
    for a, n in gaps:
        if a == 0x49b6b0: newgaps.append((a, n)); continue
        newgaps += minus(a, n)
    gaps = newgaps
    for a, n in list(gaps):
        if a == 0x49b6b0 and thunks:
            for ta in sorted(thunks):
                order.append((ta, thunk_sym.get(ta) or libsym[thunks[ta]]))
            a, n = thunk_end, n - (thunk_end - a)
            rest = minus(a, n)
            if not rest: continue
            a, n = rest[0]
        b = text[a - tva:a - tva + n]
        sec = coffw.Sec(b".text\0\0\0", 0, 0, n, b, [], 0x60000020 | ALIGN1 | coffw.LNK_COMDAT)
        fill.secs.append(sec); si = len(fill.secs) - 1
        fill.symraw.append(b".text\0\0\0" + struct.pack("<IhHBB", 0, si, 0, 3, 1))
        fill.symraw.append(struct.pack("<IHHIHB", n, 0, 0, 0, 0, 1) + b"\0\0\0")
        nm = "__rl_fill_%08x" % a
        fill.add_symbol(nm, 0, si, 0x20, 2)
        order.append((a, nm)); fillbytes += n
    fp = os.path.join(OUT, "objs", "zz_fill.obj"); open(fp, "wb").write(fill.write()); objfiles.append(fp)

    rva, rvs, rraw = secs[".rdata"]; dva, dvs, draw = secs[".data"]
    placed_data = sorted((addr - natural.get((k, si), (0, 0))[1], addr + (len(loaded[k].secs[si].data) if loaded[k].secs[si].data is not None else loaded[k].secs[si].rawsize),
                          loaded[k].secs[si].data is not None)
                         for k, kept in objs.items() for si, addr in kept.items() if not loaded[k].secs[si].flags & coffw.CNT_CODE)
    init_end = max([e for a_, e, init in placed_data if init and dva <= a_ < dva + dvs] or [dva + len(draw)])
    dat = coffw.Obj(struct.pack("<HHIIIHH", 0x14C, 0, 0, 0, 0, 0, 0)); dat.symraw = []; dat.strtab = bytearray(b"\4\0\0\0")
    datafill = collections.Counter()
    def add_fill(a, n, uninit):
        name8 = b".bss\0\0\0\0" if uninit else (b".rdata\0\0" if a < dva else b".data\0\0\0")
        data = None if uninit else stock_at(a, n)
        fl = (0xC0000080 if uninit else (0x40000040 if a < dva else 0xC0000040)) | ALIGN1 | coffw.LNK_COMDAT
        dat.secs.append(coffw.Sec(name8, 0, 0, n, data, [], fl)); si = len(dat.secs) - 1
        dat.symraw.append(name8 + struct.pack("<IhHBB", 0, si, 0, 3, 1))
        dat.symraw.append(struct.pack("<IHHIHB", n, 0, 0, 0, 0, 1) + b"\0\0\0")
        nm = "__rl_data_%08x" % a; dat.add_symbol(nm, 0, si, 0, 2); order.append((a, nm))
        datafill["bss" if uninit else ("rdata" if a < dva else "data")] += n
    for lo, hi in ((rva, rva + rvs), (dva, dva + dvs)):
        cur = lo
        for a_, e, init in [x for x in placed_data if x[1] > lo and x[0] < hi] + [(hi, hi, True)]:
            if a_ > cur:
                g0 = cur
                while g0 < min(a_, hi):
                    cut = init_end if (lo == dva and g0 < init_end < min(a_, hi)) else min(a_, hi)
                    add_fill(g0, cut - g0, lo == dva and g0 >= init_end); g0 = cut
            cur = max(cur, e)
    dp = os.path.join(OUT, "objs", "zz_data.obj"); open(dp, "wb").write(dat.write()); objfiles.append(dp)
    datasrc = collections.Counter()
    sdk_src = os.path.exists(os.path.join(XD, "sdk_source.txt"))
    for k, kept in objs.items():
        for si, addr in kept.items():
            ss = loaded[k].secs[si]
            if ss.flags & coffw.CNT_CODE:
                if k.endswith("stockdata.obj"): datasrc["text:stockdata"] += len(ss.data)
                elif os.path.dirname(k) == XD: datasrc["text:sdk" if sdk_src else "text:gensrc"] += len(ss.data)
                continue
            grp = "rdata" if addr < dva else ("bss" if ss.data is None else "data")
            who = ("stockdata" if k.endswith("stockdata.obj") else "libc" if k.startswith("LIBC:")
                   else ("sdk" if sdk_src else "guidblock") if k.endswith("guidblock.obj")
                   else ("sdk" if sdk_src else "gensrc") if os.path.dirname(k) == XD else "objects")
            datasrc[grp + ":" + who] += len(ss.data) if ss.data is not None else ss.rawsize
            if (k, si) in natural: datasrc[grp + ":align"] += natural[(k, si)][1]
            if (k, si) in common_secs: datasrc["bss:libc"] -= common_secs[(k, si)]; datasrc["bss:align"] += common_secs[(k, si)]

    order.sort()
    order += sorted(iat_order) + sorted(ilt_order) + sorted(hn_order)
    json.dump([[a, nm] for a, nm in order], open(OUT + "/order.json", "w"))
    open(OUT + "/order.txt", "w").write("".join((nm[1:] if nm.startswith("_") and not nm.startswith("__rl_") else nm) + "\n" for a, nm in order))

    open(OUT + "/order.txt", "w").write("".join((nm[1:] if nm.startswith("_") and not nm.startswith("?") else nm) + "\n" for a, nm in order))

    def win(p): return "Z:" + os.path.abspath(p).replace("/", "\\")
    env = dict(os.environ, WINEPREFIX=MAIN + "/tools/msvc/wineprefix", WINEDEBUG="-all")
    env["LIB"] = win(VC + "/LIB")
    rsp = OUT + "/objs.rsp"
    open(rsp, "w").write("\n".join('"%s"' % win(f) for f in objfiles) + "\n" +
                         "".join("/INCLUDE:%s\n" % nm for a, nm in order))
    incl = " ".join("/INCLUDE:%s" % x for x in sorted(imps))
    cmd = ["wine", VC + "/BIN/LINK.EXE", "/NOLOGO", "/OUT:" + win(OUT + "/LegoRR.exe"), "/SUBSYSTEM:WINDOWS", "/FIXED",
           "/NODEFAULTLIB", "/OPT:NOREF", "/ENTRY:WinMainCRTStartup", "/ORDER:@" + win(OUT + "/order.txt"),
           "/MAP:" + win(OUT + "/LegoRR.map"), "@" + win(rsp), win(OUT + "/stock.res")] + [win(x) for x in IMPORT_LIBS]
    with open(OUT + "/link.log", "w") as lg:
        r = subprocess.run(cmd, env=env, stdout=lg, stderr=subprocess.STDOUT, cwd=OUT, timeout=1200)
    rep = dict(placements_file=os.path.basename(PLACEMENTS) if use_data else None,
               aliases_file=os.path.basename(ALIASES) if use_data and ALIASES else None, link_exit=r.returncode, relocs=dict(stats), data_fill=dict(datafill), data_sources=dict(datasrc),
               data_rejects=data_rejects[:50], data_rejected=len(data_rejects), data_overlaps=data_overlaps, data_stale=len(data_stale),
               data_stale_list=data_stale[:40],
               init_end=hex(data_init_end), dup_symbols=dup[:20], placed_sections=len(items),
               filler_ranges=len(gaps), filler_bytes=fillbytes, abs_symbols_top=absnames.most_common(15), imports=len(imps))
    json.dump(rep, open(OUT + "/report.json", "w"), indent=1)
    print(json.dumps(rep, indent=1))

if __name__ == "__main__":
    main()
