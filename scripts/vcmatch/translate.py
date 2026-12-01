#!/usr/bin/env python3
"""Translate the source tree into C++98 for the 1990s MSVC compilers.

The source (src/) is modern C++ built by mingw GCC. Visual
C++ 5/6 predate C++11, and some of the source's idioms would compile to different
code even where they parse. This script writes a translated copy; the live tree is
never modified, so the translation can't drift from it or collide with other work.

What changes (all codegen-neutral w.r.t. the original 1999 C code, or closer to it):

  Global bindings   `T & name = *(T*)0x5570c0;` is how the DLL reaches exe globals.
                    A reference compiles to an extra pointer load on every use, so
                    each binding becomes a plain `extern T name;` (header externs
                    lose their `&`). The address goes to symbols.tsv for the
                    comparer, which checks the relocation lands on it.
  Sized enums       `enum X : uint8 {..}` has no C++98 spelling; a plain enum would
                    be 4 bytes and shift every struct field after it. These become
                    `typedef uint8 X; enum X__values {..};` -- the type keeps its
                    size and signedness, as the original C kept byte/uint fields.
  Scoped enums      `enum class X`, enum_scoped(X)/flags_scoped(X): enumerators are
                    renamed `X__V` and every `X::V` is rewritten to match.
  Aliases           `using A = B;` -> `typedef B A;`
  constexpr         functions -> `inline`, objects -> `const`.
  std::array<T,N>   in declarations -> `T name[N]` (same layout).
  common.h          stdint typedefs -> built-in types (`__int64` for 64-bit), the
                    variadic `array_of` template and the C++11-only STL includes
                    are dropped. vc98compat.h (force-included) supplies nullptr,
                    static_assert, std:: imports, a minimal std::optional, etc.

What is NOT translated: `auto`, lambdas, range-for and the C++11 library inside
function bodies. Those functions fail to compile and the driver drops them with
the error message -- rewriting them is a real source change, and usually needed
for a byte match anyway.

Usage: translate.py [--src DIR] [--out DIR]
Writes OUT/src (translated tree), OUT/symbols.tsv (name, address, kind), and
OUT/translate.log (counts and anything left untranslated).
"""
import argparse
import csv
import os
sys_path_here = os.path.dirname(os.path.abspath(__file__))
import re
import shutil
import sys

sys.path.insert(0, sys_path_here)
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
DEFAULT_SRC = os.path.join(ROOT, "src")
# Include guards keep the names of the build the matches were made with: VC5 keeps macro names with its
# other identifiers, so a guard spelled differently can change a module's code.
with open(os.path.join(ROOT, "tables/header-guards.tsv"), newline="") as _f:
    HEADER_GUARDS = {r["header"]: r["guard"] for r in csv.DictReader(_f, delimiter="\t")}
DEFAULT_OUT = os.path.join(ROOT, "build/vcmatch")
EXTS = (".h", ".hpp", ".cpp", ".inl")

INT32_TYPES = {"sint32", "int", "signed", "int32_t", "long", "BOOL", "bool32"}

log_lines = []


def log(msg):
    log_lines.append(msg)


# ---------------------------------------------------------------------------
# Global bindings: `T & name = *(T*)0xADDR;`

BIND = re.compile(
    r"^(?P<indent>[ \t]*)(?P<pre>(?:/\*.*?\*/[ \t]*)?)(?P<static>static[ \t]+)?"
    r"(?P<type>[^=;()\n]*?)[ \t]*(?P<open>\(?)[ \t]*&[ \t]*(?P<name>[\w:]+)[ \t]*\)?"
    r"(?P<arr>(?:\[[^\]\n]*\])*)[ \t]*=[ \t]*\*[ \t]*\((?P<cast>[^;\n]*)\)[ \t]*"
    r"(?P<addr>0x[0-9a-fA-F]+)[ \t]*;(?P<tail>[^\n]*)$",
    re.M,
)


def rewrite_bindings(text, path, symbols):
    def sub(m):
        name = m.group("name")
        addr = int(m.group("addr"), 16)
        symbols.append((name, addr, "data"))
        decl = "%s%s%s %s%s;" % (m.group("indent"), m.group("pre"), m.group("type").strip(),
                                 name.split("::")[-1], m.group("arr"))
        if "::" in name:
            # A qualified out-of-namespace definition; the header's extern declares it.
            return "%s// vcmatch: bound to %s: %s" % (m.group("indent"), m.group("addr"),
                                                        m.group(0).strip())
        return "%sextern %s // vcmatch: bound to %s" % (m.group("indent"),
                                                        decl.strip(), m.group("addr"))
    return BIND.subn(sub, text)


EXTERN_REF = re.compile(
    r"^(?P<lead>[ \t]*extern[ \t]+)(?P<type>[^;()&\n]*?)[ \t]*(?P<open>\(?)[ \t]*&[ \t]*"
    r"(?P<name>\w+)[ \t]*\)?(?P<arr>(?:\[[^\]\n]*\])*)[ \t]*;",
    re.M,
)


def rewrite_extern_refs(text, bound_names):
    count = [0]

    def sub(m):
        if m.group("name") not in bound_names:
            return m.group(0)
        count[0] += 1
        return "%s%s %s%s;" % (m.group("lead"), m.group("type").strip(), m.group("name"),
                               m.group("arr"))
    return EXTERN_REF.sub(sub, text), count[0]


# ---------------------------------------------------------------------------
# Enums

def match_brace(text, i):
    """text[i] == '{'; return index of the matching '}' (skips comments/strings)."""
    depth = 0
    n = len(text)
    while i < n:
        c = text[i]
        if c == "/" and text.startswith("//", i):
            i = text.find("\n", i)
            if i < 0:
                return -1
            continue
        if c == "/" and text.startswith("/*", i):
            i = text.find("*/", i) + 2
            continue
        if c in "\"'":
            j = i + 1
            while j < n and text[j] != c:
                j += 2 if text[j] == "\\" else 1
            i = j + 1
            continue
        if c == "{":
            depth += 1
        elif c == "}":
            depth -= 1
            if depth == 0:
                return i
        i += 1
    return -1


ENUM_HEAD = re.compile(
    r"\b(?:(?P<kw>enum[ \t]+class|enum)[ \t]+(?P<name>\w+)"
    r"|(?P<macro>enum_scoped|flags_scoped|enum_scoped_forward)[ \t]*\([ \t]*(?P<mname>\w+)[ \t]*\))"
    r"[ \t]*(?::[ \t]*(?P<base>\w+))?(?P<gap>[ \t]*(?://[^\n]*)?\s*)(?P<end>[{;])"
)




def enum_names(body):
    plain = re.sub(r"//[^\n]*", "", body)
    plain = re.sub(r"/\*.*?\*/", "", plain, flags=re.S)
    names = []
    for part in plain.split(","):
        m = re.match(r"\s*([A-Za-z_]\w*)", part)
        if m:
            names.append(m.group(1))
    return names


def enclosing_namespace(text, pos):
    """'A::B' when the innermost braces around pos are namespace blocks only, '' at file
    scope, None inside a class or function (the enumerators are then not namespace members)."""
    import srcscan
    stack = []
    for m in re.finditer(r"//[^\n]*|/\*.*?\*/|\bnamespace\s+(\w+)\s*\{|[{}]", srcscan.vanilla_braces(text[:pos]), re.S):
        tok = m.group(0)
        if tok.startswith("/"):
            continue
        if m.group(1):
            stack.append(m.group(1))
        elif tok == "{":
            stack.append(None)
        elif stack:
            stack.pop()
    return None if None in stack else "::".join(stack)


def rewrite_unscoped_refs(text, plain, plain_ns=None):
    """C++11 allows `X::V` for an unscoped enum's enumerator V; C++98 doesn't.
    Drop the `X::` (keeping any namespace before it). When nothing qualifies it and the
    enum is a namespace member, write the namespace instead: `using Gods98::Keys;` makes
    `Keys::KEY_NONE` visible in C++11, but not a bare `KEY_NONE` (VC5: undeclared)."""
    n = [0]
    plain_ns = plain_ns or {}

    def sub(m):
        if m.group(2) in plain[m.group(1)]:
            n[0] += 1
            ns = plain_ns.get(m.group(1))
            if ns and not text[:m.start()].endswith("::"):
                return "%s::%s" % (ns, m.group(2))
            return m.group(2)
        return m.group(0)
    if not plain:
        return text, 0
    pat = re.compile(r"\b(" + "|".join(map(re.escape, plain)) + r")::(\w+)\b")
    return pat.sub(sub, text), n[0]


def enum_body_rename(body, prefix):
    """Rename every enumerator V declared in body to prefix+V (and bare uses of
    siblings inside initialisers). Returns (new_body, names)."""
    # Strip comments for discovering names, keep them in output.
    plain = re.sub(r"//[^\n]*", "", body)
    plain = re.sub(r"/\*.*?\*/", "", plain, flags=re.S)
    names = []
    for part in plain.split(","):
        m = re.match(r"\s*([A-Za-z_]\w*)", part)
        if m:
            names.append(m.group(1))
    if not names:
        return body, names
    pat = re.compile(r"(?<![\w:.>])(" + "|".join(map(re.escape, sorted(names, key=len, reverse=True))) + r")\b")
    out = []
    # Rewrite outside comments only.
    for piece in re.split(r"(//[^\n]*|/\*.*?\*/)", body, flags=re.S):
        if piece.startswith("//") or piece.startswith("/*"):
            out.append(piece)
        else:
            out.append(pat.sub(lambda mm: prefix + mm.group(1), piece))
    return "".join(out), names


def rewrite_enums(text, scoped_out, stats, sized_out, plain_out, base_out, ns_out=None):
    """Rewrite sized/scoped enums in one file. scoped_out collects names of enums
    whose `X::V` references must be rewritten tree-wide."""
    out = []
    pos = 0
    for m in ENUM_HEAD.finditer(text):
        if m.start() < pos:
            continue
        kw = m.group("kw")
        macro = m.group("macro")
        name = m.group("name") or m.group("mname")
        base = m.group("base")
        scoped = (kw is not None and "class" in kw) or macro is not None
        if not base and not scoped:
            # plain C++98 enum: untouched, but C++11 code may still write X::V
            if m.group("end") == "{":
                rb = match_brace(text, m.end() - 1)
                if rb > 0:
                    plain_out[name] = enum_names(text[m.end():rb])
                    if ns_out is not None:
                        ns_out[name] = enclosing_namespace(text, m.start())
            continue
        if base is None:
            base = "sint32"
        if m.group("end") == ";":
            # Opaque/forward declaration.
            out.append(text[pos:m.start()])
            out.append("typedef %s %s;" % (base, name))
            base_out[name] = {"int": "sint32", "bool32": "sint32"}.get(base, base)
            pos = m.end()
            if macro == "enum_scoped_forward":
                # drop the matching `enum_scoped_forward_end(name);`
                e = re.compile(r"enum_scoped_forward_end\(\s*%s\s*\)\s*;?" % re.escape(name))
                mm = e.search(text, pos)
                if mm:
                    out.append(text[pos:mm.start()])
                    pos = mm.end()
            stats["enum_forward"] += 1
            continue
        base_out[name] = {"sint32": "sint32", "int": "sint32", "bool32": "sint32"}.get(base, base)
        lb = m.end() - 1
        rb = match_brace(text, lb)
        if rb < 0:
            log("enum %s: unmatched brace" % name)
            continue
        body = text[lb + 1:rb]
        if scoped:
            body, names = enum_body_rename(body, name + "__")
            scoped_out[name] = names
            stats["enum_scoped"] += 1
        else:
            sized_out.add(name)
            plain_out[name] = enum_names(body)
            if ns_out is not None:
                ns_out[name] = enclosing_namespace(text, m.start())
            stats["enum_sized"] += 1
        out.append(text[pos:m.start()])
        out.append("typedef %s %s;%senum %s__values {%s}" % (base, name, m.group("gap"), name, body))
        pos = rb + 1
        if macro:
            # `enum_scoped_end(name, size);` / `flags_scoped_end(name, size);` -> size check only
            e = re.compile(r"(?:enum|flags)_scoped_end(_at)?\(\s*%s\s*,\s*([^)]*)\)" % re.escape(name))
            mm = e.search(text, pos)
            if mm:
                out.append(text[pos:mm.start()])
                out.append("assert_sizeof%s(%s, %s)" % (mm.group(1) or "", name, mm.group(2)))
                pos = mm.end()
            else:
                log("enum %s: no matching *_scoped_end" % name)
    out.append(text[pos:])
    return "".join(out)


def rewrite_scoped_refs(text, scoped):
    if not scoped:
        return text, 0
    pat = re.compile(r"\b(" + "|".join(map(re.escape, scoped)) + r")::(\w+)\b")
    n = [0]

    def sub(m):
        n[0] += 1
        return "%s__%s" % (m.group(1), m.group(2))
    # `_ns_X::X` (the namespace-qualified type) -> X
    text = re.sub(r"\b_ns_(\w+)::\1\b", r"\1", text)
    return pat.sub(sub, text), n[0]


def rewrite_flag_ops(text, converted):
    """flags_end/flags_enum on an enum that is now an integer typedef: operator
    overloads on a built-in type are ill-formed, and unnecessary -- keep only the
    size check. Plain (untouched) enums keep their operators."""
    n = [0]

    def end(m):
        if m.group(1) not in converted:
            return m.group(0)
        n[0] += 1
        return "enum_end(%s," % m.group(1)

    def ops(m):
        if m.group(1) not in converted:
            return m.group(0)
        n[0] += 1
        return "/* vcmatch: flags_enum(%s) */" % m.group(1)
    text = re.sub(r"\bflags_end\(\s*(\w+)\s*,", end, text)
    text = re.sub(r"\bflags_enum\(\s*(\w+)\s*\)\s*;?", ops, text)
    return text, n[0]


# ---------------------------------------------------------------------------
# Small syntactic rewrites

USING_ALIAS = re.compile(r"^(?P<i>[ \t]*)using[ \t]+(?P<a>\w+)[ \t]*=[ \t]*(?P<b>[^;\n]+);", re.M)
STD_ARRAY_DECL = re.compile(r"std::array<\s*(?P<t>[^,<>]+?)\s*,\s*(?P<n>[^<>]+?)\s*>\s+(?P<name>\w+)(?P<rest>\s*[;=)]|\s*\{\s*\})")
CONSTEXPR = re.compile(r"\bconstexpr\b(?P<rest>[^;={]*?\()")


def small_rewrites(text, stats):
    text, n = USING_ALIAS.subn(lambda m: "%stypedef %s %s;" % (m.group("i"), m.group("b").strip(), m.group("a")), text)
    stats["using_alias"] += n
    # `std::array<T, N> a {};` (C++11 value-initialisation) -> `T a[N] = { 0 };`, which zeroes the same way
    text, n = STD_ARRAY_DECL.subn(lambda m: "%s %s[%s]%s" % (m.group("t"), m.group("name"), m.group("n"),
                                                             " = { 0 }" if "{" in m.group("rest") else m.group("rest")), text)
    stats["std_array"] += n
    text, n = CONSTEXPR.subn(lambda m: "inline" + m.group("rest"), text)
    stats["constexpr_fn"] += n
    text, n = re.subn(r"\bconstexpr\b", "const", text)
    stats["constexpr_obj"] += n
    return text


COMMON_DROP_INCLUDES = {"cstdint", "array", "type_traits", "optional"}  # C++11-only


def patch_common_h(text):
    text = text.replace("DEFINE_ENUM_FLAG_OPERATORS(name)", "VC98_ENUM_FLAG_OPERATORS(name)")
    text = text.replace("#define USE_STDINT_TYPEDEFS", "// vcmatch: #define USE_STDINT_TYPEDEFS")
    text = re.sub(r"\b(unsigned[ \t]+)?long[ \t]+long\b",
                  lambda m: "unsigned __int64" if m.group(1) else "__int64", text)
    text = re.sub(r"^#include\s*<(\w+)>", lambda m: ("// vcmatch: " + m.group(0)) if m.group(1) in COMMON_DROP_INCLUDES else m.group(0),
                  text, flags=re.M)
    # variadic array_of template
    text = re.sub(r"template <typename V, typename\.\.\. T>.*?\n}\n", "// vcmatch: array_of removed\n", text, flags=re.S)
    return text


LISTSET_STUB = """// vcmatch: C++11 ListSet iteration templates, reduced to the names the
// headers declare. The original code iterates object lists with callbacks; functions
// that use ListSet range-for drop out at compile time.
#pragma once

#include "../common.h"

#include "Errors.h"
#include "Memory.h"

namespace ListSet
{
	// Converts to any pointer (and to a count) so calls through the stand-in type-check.
	struct vcm_any
	{
		template <class T> operator T*() const { return 0; }
		operator unsigned int() const { return 0; }
	};
	template <class TCont> class WrapperCollection
	{
	public:
		WrapperCollection(TCont& cont) : m_cont(&cont) {}
		void Initialise() {}
		void Shutdown() {}
		vcm_any Add(...) { return vcm_any(); }
		void AddList(...) {}
		void Remove(...) {}
		unsigned int CountAlive() const { return 0; }
		int IndexOf(...) const { return 0; }
		bool Contains(...) const { return false; }
	protected:
		TCont* m_cont;
	};
	template <class TItem, const size_t N> struct BasicContainer
	{
		typedef TItem value_type;
		TItem* listSet[N];
		TItem* freeList;
		unsigned int listCount;
	};
	template <class TItem, const size_t N> class Collection : public WrapperCollection<BasicContainer<TItem, N> >
	{
		typedef BasicContainer<TItem, N> container_type;
		container_type m_basicCont;
	public:
		Collection() : WrapperCollection<container_type>(m_basicCont) {}
		TItem* Add() { return 0; }
	};
	template <class TItem> inline bool IsAlive(const TItem* item) { return item != 0; }
	template <class TItem> inline void MemZero(TItem* item) { ::memset(item, 0, sizeof(TItem)); }
	// Not iteration: a plain copy vanilla functions use (AITask_Clone). Same body as ListSet.hpp.
	template <class TItem> inline void MemCopy(TItem* dest, const TItem* src)
	{
		TItem* tmpNextFree = dest->nextFree;
		::memcpy(dest, src, sizeof(TItem));
		dest->nextFree = tmpNextFree;
	}
}
"""


def patch_cxx11_syntax(text, stats):
    # common.h's noinline(name) -> _noinline_name: spelled out so the scanner and
    # the object's symbol table both carry the real name.
    text, n = re.subn(r"\bnoinline\(\s*(\w+)\s*\)", r"_noinline_\1", text)
    stats["noinline"] += n
    # 64-bit literal suffixes: VC5 spells LL / ULL as i64 / ui64
    text, n = re.subn(r"\b((?:0[xX][0-9a-fA-F]+)|[0-9]+)([uU]?)(?:LL|ll)\b",
                      lambda m: m.group(1) + ("ui64" if m.group(2) else "i64"), text)
    stats["vc5_ll_literals"] += n
    # [[noreturn]] and friends
    text, n = re.subn(r"\[\[\s*\w+\s*\]\]\s*", "", text)
    stats["attributes"] += n
    # `constexpr const` already became `const const`
    text = re.sub(r"\bconst(\s+)const\b", r"const\1", text)
    # C++98 needs `> >` to close nested template argument lists
    for _ in range(3):
        text, n = re.subn(r"(<[\w:\s\*&,<]*<[\w:\s\*&,]*)>>", r"\1> >", text)
        stats["template_close"] += n
    # rvalue-reference parameters (the reference build's input system) -> plain references
    text, n = re.subn(r">\s*&&(?=\s*\w+\s*[,)=])", ">&", text)
    stats["rvalue_refs"] += n
    # ListSet member-template declarations with function-pointer parameters
    text, n = re.subn(r"^([ \t]*)(\w+::enumerable<\w+>\s+\w+\s*\(\s*\)\s*;)", r"\1// vcmatch: \2", text, flags=re.M)
    stats["listset_decls"] += n
    return text


ONE_LINE_DEF = re.compile(r"^(?P<i>[ \t]*)(?P<head>(?:inline[ \t]+)?[\w:<>\*& \t]*?\b(?P<name>~?\w+))[ \t]*\((?P<params>[^()]*)\)(?P<rest>[^\n]*)$", re.M)


def fix_header_overloads(text, converted, base_of, stats):
    """One-line definitions in headers that C++98 can't take:
      - overloads that differ only by a converted enum (now the same integer type),
      - mem-initialisers using C++11 brace-init `m({ .. })`.
    Both are the reference build conveniences (the original C had neither); comment them out."""
    seen = set()

    def key(m):
        ps = []
        for p in m.group("params").split(","):
            p = re.sub(r"=.*", "", p).strip()
            toks = re.findall(r"\w+|[\*&]", p)
            if len(toks) > 1 and re.match(r"\w", toks[-1]) and toks[-1] not in ("const",):
                toks = toks[:-1]  # parameter name
            ps.append(" ".join(base_of.get(t, t) for t in toks))
        return (m.group("name"), tuple(ps))

    def verdict(m):
        if len(m.group("head").split()) < 2:
            return None  # a macro call (assert_sizeof(X, 4); ...), not a definition
        if "({" in m.group("rest"):
            return "C++11 brace-init"
        words = re.findall(r"\w+", m.group("params"))
        if not any(t in converted or base_of.get(t) for t in words):
            seen.add(key(m))
            return None
        k = key(m)
        if k in seen:
            return "same overload after enum->int"
        seen.add(k)
        return None

    out = []
    pos = 0
    for m in ONE_LINE_DEF.finditer(text):
        if m.start() < pos:
            continue
        why = verdict(m)
        if not why:
            continue
        # Extent: through the body's closing brace, or the declaration's ';'.
        end = m.end()
        rest = m.group("rest")
        if ";" not in rest and "}" not in rest:
            lb = text.find("{", m.end())
            semi = text.find(";", m.end())
            if lb >= 0 and (semi < 0 or lb < semi):
                end = match_brace(text, lb) + 1
            elif semi >= 0:
                end = semi + 1
        seg = text[m.start():end]
        out.append(text[pos:m.start()])
        out.append("\n".join(m.group("i") + "// vcmatch (" + why + "): " + l.strip() if k == 0 else "// " + l
                             for k, l in enumerate(seg.split("\n"))))
        stats["header_defs_dropped"] += 1
        pos = end
    out.append(text[pos:])
    return "".join(out)


_ARGS = r"(?:[^()]|\([^()]*\))*"
ADDR_CAST = re.compile(
    r"\(\s*\(\s*(?P<ret>[\w:\s\*&]+?)\s*\(\s*(?P<cc>__cdecl|__stdcall|__fastcall)?\s*\*\s*\)\s*"
    r"\((?P<args>" + _ARGS + r")\)\s*\)\s*0x(?P<addr>[0-9a-fA-F]{6,8})\s*\)")


def rewrite_address_calls(text, rel, stats):
    """`((RET(__cdecl*)(ARGS))0x48de40)(...)` calls the exe through a constant
    pointer: `mov eax, imm; call eax`. The original is a direct `call rel32`, so
    give the address a name -- `vcm_0048de40`, declared before the macro or the
    enclosing function -- and the comparer resolves that name to the address."""
    import srcscan
    masked = None
    funcs = None
    inserts = {}   # offset -> declaration text
    out = []
    pos = 0
    for m in ADDR_CAST.finditer(text):
        line_start = text.rfind("\n", 0, m.start()) + 1
        line = text[line_start:text.find("\n", m.start())]
        if line.lstrip().startswith("//") or "/*" in text[line_start:m.start()]:
            continue
        addr = int(m.group("addr"), 16)
        name = "vcm_%08x" % addr
        decl = "%s %s %s(%s);" % (m.group("ret").strip(), m.group("cc") or "__cdecl", name, m.group("args").strip())
        if line.lstrip().startswith("#define"):
            at = line_start
        else:
            if funcs is None:
                funcs = srcscan.scan(text)
            f = next((f for f in funcs if f.body_open < m.start() < f.body_close), None)
            if f is None:
                continue
            at = f.sig_start
        inserts.setdefault(at, [])
        if decl not in inserts[at]:
            inserts[at].append(decl)
        out.append((m.start(), m.end(), name))
        stats["address_calls"] += 1
    if not out:
        return text
    # apply replacements and insertions back to front
    edits = [(a, b, r) for a, b, r in out] + [(at, at, "\n".join(d) + " // vcmatch: exe address\n")
                                              for at, d in inserts.items()]
    for a, b, r in sorted(edits, key=lambda e: (e[0], e[1]), reverse=True):
        text = text[:a] + r + text[b:]
    return text


def drop_modern_includes(text):
    return re.sub(r"^#include\s*<(cstdint|array|functional|type_traits|optional|memory)>",
                  r"// vcmatch: \g<0>", text, flags=re.M)


# ---------------------------------------------------------------------------

# Variadic macros that are real code, not diagnostics: expanded at every call site for VC5
# (which has no variadic macros). name -> (text before the arguments, text after them).
VC5_EXPAND = {
    "Lego_ID": ("Gods98::Config_BuildStringID(LegoRR::legoGlobs.gameName, ", ", nullptr)"),
    "Main_ID": ("Gods98::Config_BuildStringID(LegoRR::legoGlobs.gameName, \"Main\", ", ", nullptr)"),
    "Config_ID": ("Gods98::Config_BuildStringID(", ", nullptr)"),
}


CRT_MACROS = ("feof", "ferror", "getc", "putc", "getchar", "putchar", "isalpha", "isupper", "islower",
              "isdigit", "isxdigit", "isspace", "ispunct", "isalnum", "isprint", "isgraph", "iscntrl",
              "toupper", "tolower")


def expand_calls(text, stats):
    out, i = [], 0
    pat = re.compile(r"\b(%s)\s*\(" % "|".join(VC5_EXPAND))
    while True:
        m = pat.search(text, i)
        if not m:
            break
        line_start = text.rfind("\n", 0, m.start()) + 1
        if re.match(r"\s*#\s*define\s*$", text[line_start:m.start()]):  # the macro's own definition
            out.append(text[i:m.end()])
            i = m.end()
            continue
        depth, j = 1, m.end()
        while j < len(text) and depth:
            depth += {"(": 1, ")": -1}.get(text[j], 0)
            j += 1
        args = text[m.end():j - 1]
        args = expand_calls(args, stats)  # nested (Lego_ID inside something)
        pre, post = VC5_EXPAND[m.group(1)]
        out.append(text[i:m.start()] + pre + args + post)
        stats["vc5_expanded_calls"] += 1
        i = j
    out.append(text[i:])
    return "".join(out)


def vc5_rewrites(text, rel, stats):
    """Visual C++ 5.0 (1997) limits that VC6-era C++98 code still trips over."""
    # #pragma once matches path strings, and headers are reached through different
    # relative paths ("a/../b.h"): use classic include guards instead.
    if rel.endswith((".h", ".hpp")) and re.search(r"^#pragma once", text, re.M):
        guard = HEADER_GUARDS.get(rel.replace(os.sep, "/")) or "VCM_GUARD_" + re.sub(r"\W", "_", rel).upper()
        text = re.sub(r"^#pragma once[^\n]*", f"#ifndef {guard}\n#define {guard}", text, count=1, flags=re.M)
        text += f"\n#endif // {guard}\n"
        stats["vc5_guards"] += 1
    # In-class initialised integral constants are VC6+: make them enumerators.
    text, n = re.subn(r"\bstatic\s+const\s+(?:sint32|uint32|int|unsigned(?:\s+int)?|long|uint16|sint16|uint8|sint8|bool32|size_t)"
                      r"\s+(\w+)\s*=\s*([^;{}]+);", r"enum { \1 = \2 };", text)
    stats["vc5_static_const"] += n
    text = expand_calls(text, stats)
    # VC5's <stdio.h>/<ctype.h> define these as macros, so `std::isdigit(c)` expands to
    # `std::( _pctype[c] ... )`. The 1998 code called them unqualified (the macro form).
    text, n = re.subn(r"\bstd::(" + "|".join(CRT_MACROS) + r")(?=\s*\()", r"\1", text)
    stats["vc5_crt_macros"] += n
    # C++11 empty value-initialisation.
    text, n = re.subn(r"=\s*\{\s*\}", "= { 0 }", text)
    stats["vc5_empty_init"] += n
    # Variadic macros (VC8+): the rest are the reference build's diagnostics; make them evaluate-and-discard.
    def variadic(m):
        if m.group(1) in VC5_EXPAND:
            return "// vcmatch: %s is expanded at each call site" % m.group(1)
        stats["vc5_variadic_macros"] += 1
        return f"#define {m.group(1)} (void)sizeof"  # arguments are not evaluated: no code, like the original
    text = re.sub(r"^#define[ \t]+(\w+)\([^)\n]*\.\.\.\)(?:[^\n]*\\\n)*[^\n]*", variadic, text, flags=re.M)
    # The VC5 preprocessor has no true/false.
    text = re.sub(r"^([ \t]*#\s*(?:el)?if\b[^\n]*?)\btrue\b", r"\g<1>1", text, flags=re.M)
    text = re.sub(r"^([ \t]*#\s*(?:el)?if\b[^\n]*?)\bfalse\b", r"\g<1>0", text, flags=re.M)
    # A macro defined as true/false and tested with #if.
    text = re.sub(r"^([ \t]*#define[ \t]+\w+[ \t]+)true\b", r"\g<1>1", text, flags=re.M)
    text = re.sub(r"^([ \t]*#define[ \t]+\w+[ \t]+)false\b", r"\g<1>0", text, flags=re.M)
    # std::make_shared<Derived>() needs a converting member template VC5 cannot express;
    # reference-build-only code (shortcuts, input). A null shared_ptr keeps declarations compiling.
    text, n = re.subn(r"std::make_shared<[\w:]+>\(\s*\)", "0", text)
    stats["vc5_make_shared"] += n
    # VC5's DirectDraw header is DirectX 3; add the DirectX 6 structs the reference build's video code uses.
    text, n = re.subn(r"\bstd::(vector|queue)<", r"vcm_\1<", text)
    stats["vc5_vector"] += n
    # VC5 rejects a value-returning function whose body only throws; nothing is linked,
    # so a declaration is enough (these are the reference build's input classes).
    text = re.sub(r"\{\s*throw\s+std::\w+\([^)]*\);\s*\}", ";", text)
    text, n = re.subn(r"__declspec\(\s*noreturn\s*\)", "", text)
    stats["vc5_noreturn"] += n
    return text


STAT_KEYS = ("bindings", "extern_refs", "enum_sized", "enum_scoped", "enum_forward",
             "scoped_refs", "unscoped_refs", "flag_ops_dropped", "using_alias", "std_array", "constexpr_fn", "constexpr_obj", "attributes", "listset_decls", "noinline", "header_defs_dropped", "template_close", "rvalue_refs", "address_calls", "vc5_guards", "vc5_static_const", "vc5_variadic_macros", "vc5_noreturn", "vc5_make_shared", "vc5_vector", "vc5_expanded_calls", "vc5_empty_init", "vc5_crt_macros", "adl_calls", "vc5_brace_temps", "vc5_ll_literals")


def new_stats():
    return {k: 0 for k in STAT_KEYS}


def translate_files(files, stats):
    """Translate {rel: text} in place. Returns (symbols, scoped enums, state); state lets
    translate_snippet() translate a function body later the same way."""
    symbols = []
    scoped = {}
    sized_names = set()
    plain_enums = {}
    enum_base = {}
    plain_ns = {}

    # Pass 1: bindings and enum definitions (collect names).
    for rel in sorted(files):
        t = files[rel]
        t, n = rewrite_bindings(t, rel, symbols)
        stats["bindings"] += n
        t = rewrite_enums(t, scoped, stats, sized_names, plain_enums, enum_base, plain_ns)
        files[rel] = t

    state = {"bound": {name.split("::")[-1] for name, _, _ in symbols}, "scoped": scoped,
             "plain_enums": plain_enums, "plain_ns": plain_ns, "converted": set(scoped) | set(sized_names), "enum_base": enum_base}
    # Engine functions game code may call unqualified through argument-dependent lookup.
    decl = {}
    for rel in files:
        if rel.endswith((".h", ".hpp")):
            for ns, names in namespace_functions(files[rel]).items():
                decl.setdefault(ns, set()).update(names)
    others = set().union(*(v for k, v in decl.items() if k != "Gods98")) if len(decl) > 1 else set()
    state["engine_funcs"] = decl.get("Gods98", set()) - others
    # Pass 2: tree-wide reference rewrites.
    for rel in sorted(files):
        files[rel] = pass2(files[rel], rel, state, stats)
    return symbols, scoped, state


def pass2(t, rel, state, stats):
    t, n = rewrite_extern_refs(t, state["bound"])
    stats["extern_refs"] += n
    t, n = rewrite_scoped_refs(t, state["scoped"])
    stats["scoped_refs"] += n
    t, n = rewrite_unscoped_refs(t, state["plain_enums"], state.get("plain_ns"))
    stats["unscoped_refs"] += n
    t, n = rewrite_flag_ops(t, state["converted"])
    stats["flag_ops_dropped"] += n
    t = small_rewrites(t, stats)
    t = drop_modern_includes(t)
    t = patch_cxx11_syntax(t, stats)
    t = rewrite_address_calls(t, rel, stats)
    if rel.endswith(".cpp"):
        t = rewrite_brace_temps(t, stats)
    t = vc5_rewrites(t, rel, stats)
    if rel.startswith("LegoRR" + os.sep) and rel.endswith(".cpp"):  # LegoRR code, outside namespace Gods98
        t = qualify_adl_calls(t, state.get("engine_funcs"), stats)
    if rel.endswith((".h", ".hpp")):
        t = fix_header_overloads(t, state["converted"], state["enum_base"], stats)
    if rel == "common.h":
        t = patch_common_h(t)
    if rel == os.path.join("Gods98", "ListSet.hpp"):
        t = vc5_rewrites(LISTSET_STUB, rel, stats)
    return t


NS_FUNC = re.compile(r"//[^\n]*|/\*.*?\*/|\bnamespace\s+(\w+)\s*\{|[{}]|\b__cdecl\s+(\w+)\s*\(", re.S)


def namespace_functions(text):
    """{namespace: {function names declared directly in it}} for one header."""
    out, stack = {}, []
    for m in NS_FUNC.finditer(text):
        tok = m.group(0)
        if tok.startswith("/"):
            continue
        if m.group(1):
            stack.append(m.group(1))
        elif m.group(2):
            if stack and None not in stack:
                out.setdefault("::".join(stack), set()).add(m.group(2))
        elif tok == "{":
            stack.append(None)
        elif stack:
            stack.pop()
    return out


STRING = re.compile(r'"(?:[^"\\\n]|\\.)*"' + r"|'(?:[^'\\\n]|\\.)*'")


def qualify_adl_calls(text, engine_funcs, stats):
    """C++ finds an unqualified `Container_Hide(cont, ...)` in namespace Gods98 because an
    argument's type is declared there (argument-dependent lookup); VC5 doesn't, so from
    LegoRR code the call is 'undeclared identifier'. Write the namespace the call already
    resolves to. Names also declared in another namespace are left alone (ambiguous)."""
    if not engine_funcs:
        return text
    pat = re.compile(r"(?<![\w:.>~])(" + "|".join(map(re.escape, sorted(engine_funcs, key=len, reverse=True))) + r")(?=\s*\()")
    out, n = [], 0
    for piece in re.split(r"(//[^\n]*|/\*.*?\*/|" + STRING.pattern + ")", text, flags=re.S):
        if piece[:1] in ('"', "'") or piece.startswith(("//", "/*")):
            out.append(piece)
            continue
        piece, k = pat.subn(r"Gods98::\1", piece)
        n += k
        out.append(piece)
    stats["adl_calls"] += n
    return "".join(out)


# C++11 brace temporaries (`a = Point2I { x, y };`) don't compile in VC5. The original C
# assigned the members; so do that for the small aggregates whose fields are known.
BRACE_FIELDS = {
    "Point2I": "x y", "Point2F": "x y", "Point2U": "x y", "Vector3F": "x y z", "Vector4F": "x y z w",
    "ColourRGBF": "r g b", "ColourRGBAF": "r g b a", "Area2F": "x y width height",
    "Area2I": "x y width height", "Size2F": "width height", "Size2I": "width height",
    "Range2F": "min max", "Rect2F": "left top right bottom",
}
BRACE_TYPES = "|".join(BRACE_FIELDS)
BRACE_ASSIGN = re.compile(r"^([ \t]*)([A-Za-z_][\w.\[\]>-]*?)\s*=\s*(?:(?:\w+::)*(%s))\s*\{" % BRACE_TYPES, re.M)
BRACE_DECL = re.compile(r"\b((?:const\s+)?(?:\w+::)*(%s)\s+\w+)\s*(?:=\s*(?:\w+::)*\2\s*)?\{" % BRACE_TYPES)


def split_top(s):
    parts, depth, start = [], 0, 0
    for i, c in enumerate(s):
        if c in "([{":
            depth += 1
        elif c in ")]}":
            depth -= 1
        elif c == "," and depth == 0:
            parts.append(s[start:i])
            start = i
            start += 1
    parts.append(s[start:])
    return [p.strip() for p in parts if p.strip()]


def close_brace(text, i):
    depth = 0
    for j in range(i, len(text)):
        if text[j] == "{":
            depth += 1
        elif text[j] == "}":
            depth -= 1
            if depth == 0:
                return j
    return -1


def rewrite_brace_temps(text, stats):
    out, i, n = [], 0, 0
    while True:
        m = BRACE_ASSIGN.search(text, i)
        d = BRACE_DECL.search(text, i)
        if d and (not m or d.start() < m.start()):
            # `Type v = Type { ... }` / `Type v { ... }` -> `Type v = { ... }` (C++98 aggregate init)
            lb = d.end() - 1
            out.append(text[i:d.start()] + d.group(1) + " = {")
            i = lb + 1
            n += 1
            continue
        if not m:
            out.append(text[i:])
            break
        lb = m.end() - 1
        rb = close_brace(text, lb)
        semi = text[rb + 1:rb + 3].lstrip()[:1] if rb > 0 else ""
        fields = BRACE_FIELDS[m.group(3)].split()
        args = split_top(text[lb + 1:rb]) if rb > 0 else []
        # member-wise assignment changes the meaning if the right side reads the left (a swap)
        if rb < 0 or semi != ";" or len(args) != len(fields) or "(" in m.group(2) or \
                any(m.group(2) in a for a in args):
            out.append(text[i:m.end()])
            i = m.end()
            continue
        ind, lhs = m.group(1), m.group(2)
        out.append(text[i:m.start()] + " ".join("%s%s.%s = %s;" % (ind if k == 0 else "", lhs, f, a)
                                                for k, (f, a) in enumerate(zip(fields, args))))
        i = text.index(";", rb) + 1
        n += 1
    stats["vc5_brace_temps"] += n
    return "".join(out)


def translate_snippet(text, rel, state):
    """One function's source, translated as pass 2 would inside module `rel`."""
    return pass2(text, rel, state, new_stats())


def insert_counter_pad(path):
    """The source has no C++ standard library includes, but VC5's code for a function depends on a
    file-wide counter that such includes tick. vc5_counter_pad.h (unused externs and inline functions,
    nothing emitted) goes where they would be, so every module numbers its symbols as the original did."""
    s = open(path, encoding="utf-8", errors="surrogateescape").read()
    anchor = "// Windows C RunTime Header Files\n#include <direct.h>"
    if s.count(anchor) != 1 or "#include <string>" in s:
        sys.exit("translate: common.h does not have the expected include block")
    pad = open(os.path.join(os.path.dirname(os.path.abspath(__file__)), "vc5_counter_pad.h")).read()
    k = s.index(anchor)
    with open(path, "w", encoding="utf-8", errors="surrogateescape") as f:
        f.write(s[:k] + pad + "\n" + s[k:])


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--src", default=DEFAULT_SRC)
    ap.add_argument("--out", default=DEFAULT_OUT)
    args = ap.parse_args()

    dst = os.path.join(args.out, "src")
    if os.path.isdir(dst):
        shutil.rmtree(dst)
    files = {}
    for dirpath, _, names in os.walk(args.src):
        for fn in names:
            p = os.path.join(dirpath, fn)
            rel = os.path.relpath(p, args.src)
            if fn.endswith(EXTS):
                files[rel] = open(p, encoding="utf-8", errors="surrogateescape").read()
            else:
                os.makedirs(os.path.join(dst, os.path.dirname(rel)), exist_ok=True)
                shutil.copy2(p, os.path.join(dst, rel))

    stats = new_stats()
    symbols, scoped, state = translate_files(files, stats)

    for rel, t in files.items():
        p = os.path.join(dst, rel)
        os.makedirs(os.path.dirname(p), exist_ok=True)
        with open(p, "w", encoding="utf-8", errors="surrogateescape") as f:
            f.write(t)

    # Leftover modern constructs, for the log.
    left = {}
    for rel, t in files.items():
        for kw, pat in (("auto", r"\bauto\b"), ("lambda", r"\[\s*[&=]?\s*\]\s*\("),
                        ("extern-ref", r"^\s*extern[^;(]*&\s*\w+\s*;"), ("enum-class", r"\benum\s+class\b")):
            c = len(re.findall(pat, re.sub(r"//[^\n]*", "", t), flags=re.M))
            if c:
                left.setdefault(kw, []).append("%s:%d" % (rel, c))

    os.makedirs(args.out, exist_ok=True)
    with open(os.path.join(args.out, "symbols.tsv"), "w") as f:
        f.write("name\taddress\tkind\n")
        for name, addr, kind in sorted(set(symbols), key=lambda s: s[1]):
            f.write("%s\t0x%08x\t%s\n" % (name, addr, kind))
    with open(os.path.join(args.out, "translate.log"), "w") as f:
        for k, v in stats.items():
            f.write("%-14s %d\n" % (k, v))
        f.write("scoped enums: %s\n" % " ".join(sorted(scoped)))
        for kw, where in sorted(left.items()):
            f.write("left %s: %s\n" % (kw, " ".join(sorted(where))))
        for l in log_lines:
            f.write(l + "\n")
    insert_counter_pad(os.path.join(dst, "common.h"))
    print(" ".join("%s=%d" % kv for kv in stats.items()))
    print("wrote", dst, "and", os.path.join(args.out, "symbols.tsv"))


if __name__ == "__main__":
    main()
