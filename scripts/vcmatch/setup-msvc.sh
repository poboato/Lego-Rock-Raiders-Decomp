#!/bin/bash
# Install a 1990s Visual C++ compiler for vcmatch, without running its installer.
#
#   setup-msvc.sh SOURCE [NAME]
#
# SOURCE is one of:
#   - a Visual C++ 5.0 / 6.0 / Visual Studio 97 / 98 disc image (.iso)
#   - a directory holding the extracted disc
#   - a decomp.me-style compiler tarball (msvc6.0.tar.gz etc.: BIN/ INCLUDE/ LIB/)
# NAME defaults to msvc5 / msvc6 by what is found.
#
# Result: tools/msvc/NAME/{BIN,INCLUDE,LIB} plus a private Wine prefix
# tools/msvc/wineprefix (kept apart from the game's prefix). Prints the line to
# export for vcmatch.py.
set -euo pipefail
SRC="${1:?usage: setup-msvc.sh SOURCE [NAME]}"
HERE="$(cd "$(dirname "$0")" && pwd)"
ROOT="$(cd "$HERE/../.." && pwd)"
DEST_ROOT="$ROOT/tools/msvc"
export WINEPREFIX="$DEST_ROOT/wineprefix"
export WINEDEBUG=-all
mkdir -p "$DEST_ROOT"

WORK="$(mktemp -d "${TMPDIR:-/tmp}/vcmatch-msvc.XXXXXX")"
trap 'rm -rf "$WORK"' EXIT

case "$SRC" in
	*.iso|*.ISO)   echo "extracting $SRC ..."; 7z x -y -o"$WORK/disc" "$SRC" >/dev/null ;;
	*.tar.gz|*.tgz) mkdir -p "$WORK/disc"; tar -xzf "$SRC" -C "$WORK/disc" ;;
	*) [ -d "$SRC" ] || { echo "not an .iso, tarball or directory: $SRC" >&2; exit 1; }
	   ln -s "$(cd "$SRC" && pwd)" "$WORK/disc" ;;
esac

# Locate the compiler driver; case-insensitive (disc images are upper case).
CL="$(find -L "$WORK/disc" -ipath '*/bin/cl.exe' | grep -viE '/(ia64|amd64|x86_amd64|mips|alpha|ppc)/' | head -1 || true)"
[ -n "$CL" ] || { echo "no BIN/CL.EXE found under $SRC" >&2; exit 1; }
VCDIR="$(dirname "$(dirname "$CL")")"
echo "compiler found at ${VCDIR#$WORK/disc/}"

NAME="${2:-}"
if [ -z "$NAME" ]; then
	if find -L "$WORK/disc" -iname 'mspdb60.dll' | grep -q .; then NAME=msvc6
	elif find -L "$WORK/disc" -iname 'mspdb50.dll' | grep -q .; then NAME=msvc5
	else NAME=msvc; fi
fi
DEST="$DEST_ROOT/$NAME"
rm -rf "$DEST"; mkdir -p "$DEST"
for d in BIN INCLUDE LIB; do
	sub="$(find -L "$VCDIR" -maxdepth 1 -iname "$d" | head -1 || true)"
	[ -n "$sub" ] && cp -rL "$sub" "$DEST/$d"
done
# The compiler front ends load mspdb*.dll (on the discs it lives in the shared
# IDE directory, not VC/BIN).
find -L "$WORK/disc" \( -iname 'mspdb*.dll' -o -iname 'msobj*.dll' -o -iname 'msdis*.dll' \) \
	-exec cp -n {} "$DEST/BIN/" \;
# LINK.EXE needs the Visual C++ 5.0 C++ runtime (MSVCP50.DLL) under Wine
find -L "$WORK/disc" -iname 'msvcp50.dll' ! -ipath '*/debug/*' -exec cp -n {} "$DEST/BIN/" \;
[ -n "$(find "$DEST/BIN" -iname msvcp50.dll)" ] || echo "NOTE: MSVCP50.DLL is not on this disc; LINK.EXE needs it: "\
	"copy MSVCP50.DLL (Visual C++ 5.0 runtime) into $DEST/BIN" >&2

[ -d "$WINEPREFIX" ] || { echo "creating Wine prefix $WINEPREFIX"; wineboot -i >/dev/null 2>&1 || true; }

echo "smoke test:"
cat > "$WORK/t.cpp" <<'EOF'
int g;
int __cdecl get_g(void) { return g; }
EOF
( cd "$WORK" && wine "$DEST/BIN/CL.EXE" /nologo /c /O2 /Gy /Fot.obj t.cpp 2>&1 | tr -d '\r' ) || true
wine "$DEST/BIN/CL.EXE" 2>&1 | tr -d '\r' | head -2 || true
if [ -f "$WORK/t.obj" ]; then
	echo "OK: compiled a test function"
	objdump -d "$WORK/t.obj" 2>/dev/null | grep -A3 'get_g' | head -4 || true
else
	echo "WARNING: test compile produced no object" >&2
fi
echo
echo "export VCMATCH_VC=$DEST"
