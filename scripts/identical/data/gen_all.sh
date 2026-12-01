#!/bin/bash
set -euo pipefail
D="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT="$(cd "$D/../../.." && pwd)"
OUT="${1:?usage: gen_all.sh BUILD_DIR [IDENTITY_PLACEMENT]}"
PLACEMENT="$(realpath "${2:-$ROOT/build/identical/placement.json}")"
if [ -L "$OUT" ]; then
    echo "gen_all.sh: $OUT is a symlink ; pass another directory" >&2; exit 1
fi
[ -f "$PLACEMENT" ] || { echo "gen_all.sh: $PLACEMENT missing: run scripts/identical/build.sh" >&2; exit 1; }
mkdir -p "$OUT"; OUT="$(cd "$OUT" && pwd)"
L="$OUT/work"; rm -rf "$L"; mkdir -p "$L/obj" "$L/glob" "$L/check" "$L/data"
export EXE_LINK_WORK="$L" PYTHONPATH="$D${PYTHONPATH:+:$PYTHONPATH}"
cd "$L"
step() { echo "== $*"; }

step "1. object snapshot"
cp "$ROOT"/build/vcmatch/msvc/obj/*.obj obj/

step "2. unresolved externals (object scan), C-name aliases, GUIDs missing from UUID.LIB"
python3 "$D/probe/unresolved.py" t1_unresolved.json
python3 "$D/probe/gen_alias.py" t1_unresolved.json alias.obj
python3 "$D/probe/gen_guids.py" t1_unresolved.json guids_sd.cpp
python3 "$D/cl.py" guids_sd.cpp guids_sd.obj /TP /O2
python3 "$D/probe/unresolved.py" t2_unresolved.json "$L/alias.obj" "$L/guids_sd.obj"

step "3. globals evidence: bindings, VC5 sizeof, disc addresses"
python3 "$D/globals/parse.py"
python3 "$D/globals/sizes.py"
USE_H=1 python3 "$D/globals/sizes.py"
USE_H=2 python3 "$D/globals/sizes.py"
python3 "$D/globals/xref.py"

step "4. duplicate bodies: keep the one that matches stock"
python3 "$D/dups/find_dups.py" obj check/dups.json
python3 "$D/dups/objprep.py" obj obj3 check/dups.json check/dup_pairs.txt

step "5. generated sources: GUID block, NERPs tables"
python3 "$D/gensrc/gen_guidblock.py" guidblock.c idl_aliases.txt
NERPS_GEN=$(python3 -c 'import json,sys; print(int(any(k.startswith("?c_nerpsFunctions@") for k in json.load(open(sys.argv[1])))))' t2_unresolved.json)
if [ "$NERPS_GEN" = 1 ]; then python3 "$D/gensrc/gen_nerps_tables.py" nerps_tables.cpp; fi
python3 "$D/cl.py" guidblock.c guidblock.obj /TC /O2
python3 "$D/gensrc/gen_dinput_formats.py" .
python3 "$D/gensrc/gen_globals_init.py" globals
for f in globals/g_*.cpp; do [ -e "$f" ] || continue; python3 "$D/cl.py" "$f" "${f%.cpp}.obj" /TP /O2 /Gy /GX- /GR-; done
python3 "$D/cl.py" c_dfDIMouse.c c_dfDIMouse.obj /TC /O2
python3 "$D/cl.py" c_dfDIKeyboard.c c_dfDIKeyboard.obj /TC /O2
if [ "$NERPS_GEN" = 1 ]; then python3 "$D/cl.py" nerps_tables.cpp nerps_tables.obj /TP /O2 /Gy /GX- /GR-; fi

step "6. aliases"
python3 "$D/aliases/merge.py" all_aliases.txt alias.obj.txt "$D/aliases/vcm_pairs.txt" check/dup_pairs.txt idl_aliases.txt
python3 "$D/aliases/pairs_obj.py" all_aliases.txt aliases.obj

step "7. data placement"
python3 "$D/place/place_data.py"
python3 "$D/place/place_sites.py"
if [ "$NERPS_GEN" = 1 ]; then python3 "$D/place/merge_nerps.py" data/placements2.json data/placements3.json
else python3 -c 'import json,sys; json.dump([p for p in json.load(open(sys.argv[1])) if p["src"] != "game_Shortcuts.obj"], open(sys.argv[2], "w"), indent=1)' data/placements2.json data/placements3.json; fi
python3 "$D/place/merge_dinput.py" data/placements3.json data/placements4.json
python3 "$D/place/place_libc_sites.py" data/placements4.json data/placements5.json "$PLACEMENT"
python3 "$D/place/merge_globals.py" data/placements5.json data/placements6.json globals/globals_init.json
python3 "$D/place/place_data_relocs.py" data/placements6.json data/placements6.json

step "8. LIBC COMMON symbols"
python3 "$D/place/libc_common.py" data/libc_common_addr.json "$PLACEMENT"

step "9. stockdata.obj: the remaining stock data as symbolic sections"
PLACEMENTS=placements6.json python3 "$D/gen_stockdata.py" stockdata.obj

step "publish to $OUT"
rm -f "$OUT"/placements*.json "$OUT"/*aliases_v*.txt "$OUT"/*aliases_v*.obj "$OUT"/g_*.obj
rm -f "$OUT/nerps_tables.obj"
cp stockdata.obj stockdata.obj.json guidblock.obj c_dfDIMouse.obj c_dfDIKeyboard.obj "$OUT/"
if [ "$NERPS_GEN" = 1 ]; then cp nerps_tables.obj "$OUT/"; fi
cp data/placements6.json "$OUT/placements6.json"
for f in globals/g_*.obj; do if [ -e "$f" ]; then cp "$f" "$OUT/"; fi; done
cp all_aliases.txt "$OUT/all_aliases_v5.txt"
cp aliases.obj "$OUT/aliases_v5.obj"
