"""Paths shared by the generators."""
import os, sys

D = os.path.dirname(os.path.abspath(__file__))
R = os.path.dirname(os.path.dirname(os.path.dirname(D)))
L = os.environ.get("EXE_LINK_WORK") or sys.exit("EXE_LINK_WORK is not set (run scripts/identical/build.sh)")
sys.path.insert(0, os.path.join(R, "scripts", "vcmatch"))
