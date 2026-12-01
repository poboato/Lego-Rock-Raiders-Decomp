#!/bin/bash
# Rebuild LegoRR.exe byte for byte from the compiled objects (build/vcmatch/msvc/obj, from `vcmatch.py run`) with
# VC5 LINK, then check its SHA-256 against the disc's. Every byte the build needs that is not compiled from the
# source (C runtime data, resources, the import table, alignment fill, the header time stamps) is read from your own
# bin/LegoRR.exe.
# Output: build/LegoRR.exe. Wine runs only VC5 CL, LIB, CVTRES and LINK.
set -euo pipefail
D="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT="$(cd "$D/../.." && pwd)"
WANT=c3d8ce23f1aa21814950c77e713ec176599506d4e71758cf1cf709525e581e0f
[ -f "$ROOT/bin/LegoRR.exe" ] || { echo "bin/LegoRR.exe (your disc copy) is missing" >&2; exit 1; }
[ "$(sha256sum < "$ROOT/bin/LegoRR.exe" | cut -d' ' -f1)" = "$WANT" ] || { echo "bin/LegoRR.exe is not the disc executable (SHA-256 differs)" >&2; exit 1; }
ls "$ROOT"/build/vcmatch/msvc/obj/*.obj > /dev/null 2>&1 || { echo "no objects: run scripts/vcmatch/vcmatch.py run --compiler msvc first" >&2; exit 1; }
W="$ROOT/build/identical"; rm -rf "$W"; mkdir -p "$W/out"
export TMPDIR="${TMPDIR:-/tmp}"
cd "$D"
python3 map.py > "$W/map.log"
python3 place.py > "$W/place.log"
bash data/gen_all.sh "$W/data" "$W/placement.json" > "$W/data.log" 2>&1 \
    || { tail -20 "$W/data.log"; echo "data generation failed (log: $W/data.log)" >&2; exit 1; }
python3 stockimp.py > /dev/null
python3 mkimplib.py > /dev/null
python3 mkres.py > /dev/null
python3 linkexe.py > /dev/null || { tail -20 "$W/out/link.log"; echo "link failed" >&2; exit 1; }
python3 stamp.py "$W/out/LegoRR.exe" $(python3 - "$ROOT/bin/LegoRR.exe" <<'PY'
import struct, sys
d = open(sys.argv[1], "rb").read(); pe = struct.unpack_from("<I", d, 0x3C)[0]
osz = struct.unpack_from("<H", d, pe + 20)[0]; n = struct.unpack_from("<H", d, pe + 6)[0]
rva = struct.unpack_from("<I", d, pe + 24 + 96 + 16)[0]
base = [ro for vs, va, rs, ro in (struct.unpack_from("<IIII", d, pe + 24 + osz + 40 * i + 8) for i in range(n)) if va == rva][0]
print("%#x %#x" % (struct.unpack_from("<I", d, pe + 8)[0], struct.unpack_from("<I", d, base + 4)[0]))
PY
)
cp "$W/out/LegoRR.exe" "$ROOT/build/LegoRR.exe"
GOT="$(sha256sum < "$ROOT/build/LegoRR.exe" | cut -d' ' -f1)"
echo "build/LegoRR.exe SHA-256 $GOT"
if [ "$GOT" = "$WANT" ]; then echo "IDENTICAL to the disc executable"; else echo "DIFFERENT from the disc executable" >&2; exit 1; fi
