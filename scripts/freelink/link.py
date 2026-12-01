"""Part of the game build (see README.md)."""
import os, sys, glob, subprocess
from paths import R
VC = os.path.join(R, "tools/msvc/msvc5")
def w(p): return "Z:" + os.path.realpath(p).replace("/", "\\")
out, objdir = sys.argv[1:3]; extra = sys.argv[3:]
base = os.path.splitext(out)[0]
libs = ["LIBC.LIB", "KERNEL32.LIB", "USER32.LIB", "GDI32.LIB", "ADVAPI32.LIB", "OLE32.LIB", "WINMM.LIB", "VFW32.LIB",
        "DDRAW.LIB", "DSOUND.LIB", "D3DRM.LIB", "UUID.LIB"]
rsp = base + ".rsp"
lines = ["/NOLOGO", "/SUBSYSTEM:WINDOWS", "/BASE:0x400000", "/STACK:0x100000", "/HEAP:0x100000",
         '"/OUT:%s"' % w(out), '"/MAP:%s"' % w(base + ".map"), '"/LIBPATH:%s"' % w(os.path.join(VC, "LIB"))]
lines += ['"%s"' % w(o) for o in sorted(glob.glob(os.path.join(objdir, "*.obj")))] + ['"%s"' % w(e) for e in extra] + libs
open(rsp, "w").write("\r\n".join(lines) + "\r\n")
env = dict(os.environ, WINEPREFIX=os.path.join(R, "tools/msvc/wineprefix"), WINEDEBUG="-all")
r = subprocess.run(["wine", os.path.join(VC, "BIN/LINK.EXE"), "@" + w(rsp)], env=env, capture_output=True, text=True, errors="replace", timeout=900)
log = r.stdout + r.stderr; open(base + ".log", "w").write(log)
errors = [l for l in log.splitlines() if " error " in l or "fatal error" in l]
print("LINK exit %d, %d error lines" % (r.returncode, len(errors))); [print("  " + e) for e in errors[:20]]
sys.exit(r.returncode)
