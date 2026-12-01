"""Paths shared by the generators."""
import os, sys
D = os.path.dirname(os.path.abspath(__file__))
R = os.path.dirname(os.path.dirname(D))
W = os.environ.get("EXE_SRC_WORK") or sys.exit("EXE_SRC_WORK is not set (run scripts/freelink/build.sh)")
sys.path.insert(0, os.path.join(R, "scripts", "vcmatch"))
