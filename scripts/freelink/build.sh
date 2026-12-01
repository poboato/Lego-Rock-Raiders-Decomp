#!/bin/bash
# Free-layout LegoRR.exe: VC5 LINK places every function and global itself, so source changes of any size
# build. It behaves like the original but its bytes differ. Output: build/freelink/LegoRR.exe.
set -euo pipefail; shopt -s nullglob
F="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT="$(cd "$F/../.." && pwd)"
D="$ROOT/scripts/identical/data"
OUT="${1:-$ROOT/build/freelink}"
mkdir -p "$OUT"; OUT="$(cd "$OUT" && pwd)"
W="$OUT/work"; rm -rf "$W"; mkdir -p "$W/obj" "$W/glob" "$W/check" "$W/data"
export EXE_LINK_WORK="$W" EXE_SRC_WORK="$W" TMPDIR="${TMPDIR:-/tmp}"
cd "$W"
step() { echo "== $*"; }
shared() { PYTHONPATH="$D" python3 "$@"; }
own()    { PYTHONPATH="$F" python3 "$@"; }

step "1. object snapshot"
cp "$ROOT"/build/vcmatch/msvc/obj/*.obj obj/

step "2. unresolved externals, C-name aliases, GUIDs missing from UUID.LIB"
shared "$D/probe/unresolved.py" t1_unresolved.json
shared "$D/probe/gen_alias.py" t1_unresolved.json alias.obj
shared "$D/probe/gen_guids.py" t1_unresolved.json guids_sd.cpp
shared "$D/cl.py" guids_sd.cpp guids_sd.obj /TP /O2
shared "$D/probe/unresolved.py" t2_unresolved.json "$W/alias.obj" "$W/guids_sd.obj"

step "3. globals evidence"
shared "$D/globals/parse.py"
shared "$D/globals/sizes.py"
USE_H=1 shared "$D/globals/sizes.py"
USE_H=2 shared "$D/globals/sizes.py"
shared "$D/globals/xref.py"

step "4. duplicate bodies and import shadowing"
shared "$D/dups/find_dups.py" obj check/dups.json
own "$F/import_override.py" obj check/dups.json
shared "$D/dups/objprep.py" obj obj3 check/dups.json check/dup_pairs_all.txt
grep -v ' -> __sd_import_override_unused__$' check/dup_pairs_all.txt > check/dup_pairs.txt || true

step "5. generated sources"
shared "$D/gensrc/gen_guidblock.py" guidblock.c idl_aliases.txt
shared "$D/gensrc/gen_nerps_tables.py" nerps_tables.cpp
shared "$D/cl.py" guidblock.c guidblock.obj /TC /O2
shared "$D/gensrc/gen_dinput_formats.py" .
shared "$D/gensrc/gen_globals_init.py" globals
for f in globals/g_*.cpp; do shared "$D/cl.py" "$f" "${f%.cpp}.obj" /TP /O2 /Gy /GX- /GR-; done
shared "$D/cl.py" c_dfDIMouse.c c_dfDIMouse.obj /TC /O2
shared "$D/cl.py" c_dfDIKeyboard.c c_dfDIKeyboard.obj /TC /O2
shared "$D/cl.py" nerps_tables.cpp nerps_tables.obj /TP /O2 /Gy /GX- /GR-

step "6. aliases"
shared "$D/aliases/merge.py" all_aliases.txt alias.obj.txt "$D/aliases/vcm_pairs.txt" check/dup_pairs.txt idl_aliases.txt
shared "$D/aliases/pairs_obj.py" all_aliases.txt aliases.obj

step "7. globals.obj, trap.obj, DINPUT.LIB"
GENSRC=(guidblock.obj nerps_tables.obj c_dfDIMouse.obj c_dfDIKeyboard.obj globals/g_*.obj)
mapfile -t GENSRC < <(PYTHONPATH="$ROOT/scripts/vcmatch" python3 - "$W/obj3" "${GENSRC[@]}" <<'PY'
import sys, glob, binfmt
ours = {s.name for o in glob.glob(sys.argv[1] + "/*.obj") for s in binfmt.Coff(o).symbols.values() if s.storage == 2 and s.section > 0}
for g in sys.argv[2:]:
    d = {s.name for s in binfmt.Coff(g).symbols.values() if s.storage == 2 and s.section > 0 and not s.name.startswith("??_C@")}
    if d and d <= ours: print("left out %s: %s" % (g, sorted(d)), file=sys.stderr); continue
    if d & ours: sys.exit("%s defines %s, which our objects also define" % (g, sorted(d & ours)))
    print(g)
PY
)
own "$F/gen_globals.py" globals.obj "${GENSRC[@]}"
shared "$D/cl.py" "$F/trap.c" trap.obj /TC /O2
WINEPREFIX="$ROOT/tools/msvc/wineprefix" WINEDEBUG=-all wine "$ROOT/tools/msvc/msvc5/BIN/LIB.EXE" /NOLOGO /MACHINE:IX86 \
    "/DEF:Z:$(echo "$F/dinput.def" | tr / '\\')" "/OUT:Z:$(echo "$W/DINPUT.LIB" | tr / '\\')" > lib.log 2>&1
EXTRA=(aliases.obj globals.obj trap.obj DINPUT.LIB "${GENSRC[@]}")
shared "$D/probe/unresolved.py" t3_unresolved.json "$W/alias.obj" "$W/guids_sd.obj" "$W/aliases.obj" "$W/globals.obj" "$W/trap.obj" "${GENSRC[@]/#/$W/}"
own "$F/alias_disc.py" obj3 t3_unresolved.json alias_disc.obj globals.obj "${GENSRC[@]}"
EXTRA+=(alias_disc.obj)

step "8. link, give hard-coded stock addresses real relocations, relink"
own "$F/link.py" first.exe obj3 "${EXTRA[@]}"
own "$F/hardcoded.py" first.exe first.map obj3 check/hardcoded_first.json
own "$F/patch_hardcoded.py" check/hardcoded_first.json first.exe first.map obj3 obj4 "$W/sdconsts.obj" > check/patch.log
own "$F/link.py" LegoRR.exe obj4 "${EXTRA[@]}" sdconsts.obj

step "9. checks"
own "$F/hardcoded.py" LegoRR.exe LegoRR.map obj4 check/hardcoded_final.json
if grep -q "unresolved external" LegoRR.log; then echo "unresolved externals in the final link" >&2; exit 1; fi
cp LegoRR.exe LegoRR.map "$OUT/"
echo "built $OUT/LegoRR.exe ($(stat -c %s "$OUT/LegoRR.exe") bytes)"
