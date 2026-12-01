"""Compile one generated source with VC5 CL."""
import os, subprocess, sys
from paths import R
src, obj, flags = sys.argv[1], sys.argv[2], sys.argv[3:]
VC = os.environ.get("VCMATCH_VC") or R + "/tools/msvc/msvc5"
def w(p): return "Z:" + os.path.realpath(p).replace("/", "\\")
env = dict(os.environ, WINEPREFIX=R + "/tools/msvc/wineprefix", WINEDEBUG="-all")
if os.path.exists(obj): os.unlink(obj)
r =subprocess.run(["wine", VC + "/BIN/CL.EXE", "/nologo", "/c"] + flags + ["/Fo" + w(obj), w(src)],
                   env=env, capture_output=True, text=True, errors="replace", timeout=600)
if r.returncode or not os.path.exists(obj):
    sys.exit("CL failed for %s (exit %d):\n%s" % (src, r.returncode, r.stdout + r.stderr))
print("compiled", os.path.basename(obj))
