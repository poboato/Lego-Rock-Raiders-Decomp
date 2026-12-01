"""Find function definitions in a C++ source file.

A light scanner, not a parser: it tracks braces (skipping comments, strings and
preprocessor lines), treats `namespace X {` / `extern "C" {` as transparent
scopes, and calls a top-level `{` a function body when the code before it ends
in `)` (optionally followed by cv/specifier words or a constructor initialiser
list). Good enough for this codebase's plain C-style functions.
"""
import re

MARKER = re.compile(r"^[ \t]*// <LegoRR\.exe @([0-9a-fA-F]{8})>", re.M)


class Func:
    __slots__ = ("name", "qualname", "sig_start", "body_open", "body_close", "line_start", "line_end", "address",
                 "params_close")

    def __init__(self, **kw):
        for k, v in kw.items():
            setattr(self, k, v)
        if not hasattr(self, "address"):
            self.address = None

    def __repr__(self):
        return "Func(%s @%s lines %d-%d)" % (self.qualname, self.address and hex(self.address), self.line_start, self.line_end)


def _mask(text, mod_braces=True):
    """Copy of text with comments, string/char literals and preprocessor lines
    blanked to spaces (newlines kept), so offsets and line numbers line up."""
    out = list(text)
    n = len(text)
    i = 0
    line_start = True
    while i < n:
        c = text[i]
        if line_start and c in " \t":
            i += 1
            continue
        if line_start and c == "#":
            # preprocessor line, with continuations
            j = i
            while j < n:
                if text[j] == "\n" and text[j - 1] != "\\":
                    break
                j += 1
            for k in range(i, j):
                if out[k] != "\n":
                    out[k] = " "
            i = j
            continue
        line_start = False
        if c == "\n":
            line_start = True
            i += 1
            continue
        if text.startswith("//", i):
            j = text.find("\n", i)
            j = n if j < 0 else j
            for k in range(i, j):
                out[k] = " "
            i = j
            continue
        if text.startswith("/*", i):
            j = text.find("*/", i + 2)
            j = n if j < 0 else j + 2
            for k in range(i, j):
                if out[k] != "\n":
                    out[k] = " "
            i = j
            continue
        if c in "\"'":
            j = i + 1
            while j < n and text[j] != c and text[j] != "\n":
                j += 2 if text[j] == "\\" else 1
            for k in range(i + 1, min(j, n)):
                out[k] = " "
            i = j + 1
            continue
        i += 1
    return "".join(out)


def vanilla_braces(text):
    """`text` unchanged (kept for callers that scan braces in the raw text)."""
    return text



_CLASS_HEAD = re.compile(r"(?:^|[;}\s])(?:template\s*<[^>]*>\s*)?(?:class|struct|union)\s+(?:__declspec\([^)]*\)\s*)?(\w+)\s*(?::[^{;()]*)?$")
_FUNC_TAIL = re.compile(r"\)\s*(?:const\s*)?(?:noexcept\s*)?(?::[^;{}]*)?$")
_NAME_BEFORE_PAREN = re.compile(r"((?:\w+\s*::\s*)*~?\w+)\s*$")
_NOINLINE_BEFORE_PAREN = re.compile(r"((?:\w+\s*::\s*)*)noinline\s*\(\s*(\w+)\s*\)\s*$")


def scan(text):
    """Return a list of Func for every function definition in text."""
    m = _mask(text)
    # String literals were blanked including their quotes' contents; restore the
    # `extern "C"` spelling for the namespace test.
    funcs = []
    stack = []  # entries: ("ns", name) or ("code", None)
    last_stmt_end = 0
    line_of = _line_index(text)
    i = 0
    n = len(m)
    while i < n:
        c = m[i]
        if c == "{":
            head = m[last_stmt_end:i]
            code_depth = sum(1 for k, _ in stack if k == "code")
            if code_depth == 0:
                hs = head.strip()
                nsm = re.search(r"\bnamespace\s+(\w+)\s*$|\bnamespace\s*$|\bextern\s+\"\s*\"\s*$", hs)
                if nsm:
                    stack.append(("ns", nsm.group(1)))
                    last_stmt_end = i + 1
                    i += 1
                    continue
                clm = _CLASS_HEAD.search(hs)
                if clm:
                    stack.append(("ns", clm.group(1)))  # members qualify like a namespace
                    last_stmt_end = i + 1
                    i += 1
                    continue
                tail = _FUNC_TAIL.search(head.rstrip())
                if tail and "=" not in head[: tail.start()].split("(")[0]:
                    close = _match(m, i)
                    if close < 0:
                        break
                    paren = _open_paren(m, last_stmt_end, last_stmt_end + tail.start())
                    nm = _NAME_BEFORE_PAREN.search(m[last_stmt_end:paren]) if paren is not None else None
                    # common.h's `noinline(X)` in a signature (untranslated source): `_noinline_X`,
                    # the name translate.py gives it
                    ni = _NOINLINE_BEFORE_PAREN.search(m[last_stmt_end:paren]) if paren is not None else None
                    if ni:
                        nm = re.match(r"(.*)", re.sub(r"\s+", "", ni.group(1)) + "_noinline_" + ni.group(2))
                    if nm:
                        name = re.sub(r"\s+", "", nm.group(1))
                        nss = [x for k, x in stack if k == "ns" and x]
                        qual = name if "::" in name and nss and name.startswith(nss[0] + "::") else "::".join(nss + [name])
                        sig = last_stmt_end
                        while sig < i and m[sig] in " \t\n\r":
                            sig += 1
                        funcs.append(Func(name=name.split("::")[-1], qualname=qual, sig_start=sig,
                                          body_open=i, body_close=close,
                                          params_close=last_stmt_end + tail.start(),
                                          line_start=line_of(sig), line_end=line_of(close)))
                    i = close + 1
                    last_stmt_end = i
                    continue
            stack.append(("code", None))
        elif c == "}":
            if stack:
                stack.pop()
            last_stmt_end = i + 1
        elif c == ";":
            if not any(k == "code" for k, _ in stack):
                last_stmt_end = i + 1
        elif c == ":" and not any(k == "code" for k, _ in stack):
            # `public:` etc. inside a class body
            if re.search(r"\b(?:public|private|protected)\s*$", m[last_stmt_end:i]):
                last_stmt_end = i + 1
        i += 1

    # Attach address markers: a marker belongs to the first definition after it,
    # with nothing but comments/blank lines (and attributes) between.
    for mk in MARKER.finditer(text):
        pos = mk.end()
        for f in funcs:
            if f.sig_start >= pos:
                between = m[pos:f.sig_start]
                if between.strip() == "":
                    f.address = reference_address(f.qualname, mk.group(1))
                break
    return funcs


_MARKER_MAP = None


def reference_address(qualname, disc):
    """A function's comment gives its LegoRR.exe address; the verifier works in the reference address
    space of the tables: translate through tables/marker-addresses.tsv (None when there is no pair)."""
    global _MARKER_MAP
    if _MARKER_MAP is None:
        import csv
        import os
        p = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "tables", "marker-addresses.tsv")
        with open(p, newline="") as fh:
            _MARKER_MAP = {(r["function"], int(r["legorr_addr"], 16)): int(r["reference_addr"], 16)
                           for r in csv.DictReader(fh, delimiter="\t")}
    return _MARKER_MAP.get((qualname, int(disc, 16)))


def _match(m, i):
    depth = 0
    for j in range(i, len(m)):
        if m[j] == "{":
            depth += 1
        elif m[j] == "}":
            depth -= 1
            if depth == 0:
                return j
    return -1


def _open_paren(m, lo, close_paren):
    """Index of the '(' matching the ')' at close_paren."""
    depth = 0
    for j in range(close_paren, lo - 1, -1):
        if m[j] == ")":
            depth += 1
        elif m[j] == "(":
            depth -= 1
            if depth == 0:
                return j
    return None


def _line_index(text):
    starts = [0]
    for i, c in enumerate(text):
        if c == "\n":
            starts.append(i + 1)
    import bisect

    def line_of(off):
        return bisect.bisect_right(starts, off)
    return line_of


def blank_function(text, f):
    """Remove a definition, keeping every newline so later line numbers hold."""
    seg = text[f.sig_start:f.body_close + 1]
    repl = re.sub(r"[^\n]", "", seg)
    note = "/*vcmatch:dropped %s*/" % f.qualname
    return text[:f.sig_start] + note + repl + text[f.body_close + 1:]


def toplevel_statement(text, line):
    """(start, end) of the namespace-scope statement (declaration, struct, global
    with initialiser...) that contains `line`, or None. Functions and namespace
    openings are not statements here: functions are dropped with blank_function."""
    m = _mask(text)
    line_of = _line_index(text)
    depth = 0          # brace depth inside the current statement
    ns_depth = 0
    start = 0
    i = 0
    n = len(m)
    while i < n:
        c = m[i]
        if c == "{":
            if depth == 0:
                hs = m[start:i].strip()
                if re.search(r"\bnamespace(\s+\w+)?\s*$|\bextern\s+\"\s*\"\s*$", hs):
                    ns_depth += 1
                    start = i + 1
                    i += 1
                    continue
                if _FUNC_TAIL.search(hs):
                    close = _match(m, i)
                    if close < 0:
                        return None
                    if line_of(start) <= line <= line_of(close):
                        return None  # inside a function
                    start = close + 1
                    i = close + 1
                    continue
            depth += 1
        elif c == "}":
            if depth == 0:
                ns_depth -= 1  # closing a namespace
                start = i + 1
            else:
                depth -= 1
        elif c == ";" and depth == 0:
            s = start
            while s < i and m[s] in " \t\r\n":
                s += 1
            if line_of(s) <= line <= line_of(i):
                return (s, i + 1)
            start = i + 1
        i += 1
    return None


def blank_range(text, start, end, note):
    seg = text[start:end]
    return text[:start] + "/*vcmatch:dropped %s*/" % note + re.sub(r"[^\n]", "", seg) + text[end:]


def to_declaration(text, f):
    """Turn a definition into a declaration: drop the constructor initialiser list
    and the body, keep trailing qualifiers (const, override...). Newlines kept."""
    between = text[f.params_close + 1:f.body_open]
    quals = re.match(r"[\s\w]*", between).group(0)
    quals = re.sub(r"\s+", " ", quals).strip()
    if between.lstrip().startswith(":"):
        quals = ""
    seg = text[f.params_close + 1:f.body_close + 1]
    return (text[:f.params_close + 1] + (" " + quals if quals else "") + ";" +
            re.sub(r"[^\n]", "", seg) + text[f.body_close + 1:])
