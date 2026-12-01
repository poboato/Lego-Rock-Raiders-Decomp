#!/usr/bin/env python3
"""vcmatch: compile our C++ with the original compiler and compare every function's
machine code against the exe.

  vcmatch.py run      [--compiler C] [--jobs N] [--only SUBSTR]   translate + build + compare
  vcmatch.py translate [--compiler C]                             translate + repair headers
  vcmatch.py build    [--compiler C] [--jobs N] [--only SUBSTR]   compile, dropping functions that fail
  vcmatch.py compare  [--compiler C]                              compare objects with the exe
  vcmatch.py show     [--compiler C] NAME|ADDR                    side-by-side disassembly
  vcmatch.py summary  [--compiler C]

Compilers (see COMPILERS below):
  msvc     Visual C++ under Wine -- the real thing. Needs VCMATCH_VC (the
           directory holding BIN/ and INCLUDE/ of VC5 or VC6).
  gcc98    mingw GCC in C++98 mode. A stand-in that exercises the translation and
           the whole pipeline; its code will not byte-match a 1999 MSVC build.

Outputs under build/vcmatch/<compiler>/: src/ (the translated tree, headers
repaired for that compiler), headers.json, obj/, build.json (per module: dropped
functions with the first error), results.tsv (per function), summary.txt.

Statuses (results.tsv):
  match           every byte identical, every relocation lands on the same target
  match-data      as match, but some data relocations were only checked by content
                  (string/float literals) or point at DLL-only data
  reloc-diff      bytes identical but a relocation targets a different symbol --
                  e.g. a call to the wrong function or a read of the wrong global
  diff            code bytes differ
  nocompile       dropped from its module: the compiler rejected it (error kept)
  missing         marked in source, but no compiled symbol was found
"""
import argparse
import csv
import glob
import json
import os
import re
import shutil
import struct
import subprocess
import sys
import tempfile
import threading
from concurrent.futures import ThreadPoolExecutor

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, HERE)
import binfmt  # noqa: E402
import srcscan  # noqa: E402

OUT = os.path.join(ROOT, "build/vcmatch")
TSRC = None  # translated tree of the selected compiler: OUT/<compiler>/src (set in main)
EXE = os.environ.get("VCMATCH_REFERENCE_EXE", "")   # optional: the executable of the tables' reference addresses
DUMP = os.path.join(ROOT, "tables/function-list.txt")
HOOKS = os.path.join(ROOT, "tables/hook-addresses.tsv")
MODULE_DIRS = ("LegoRR", "Gods98")
EXTRA_MODULES = ("legacy.cpp",)

GCC_ERR = re.compile(r"^(?P<file>[^:\n]+):(?P<line>\d+):(?:\d+:)? (?:fatal )?error: (?P<msg>.*)$", re.M)
MSVC_ERR = re.compile(r"^(?P<file>[^\n(]+)\((?P<line>\d+)\)\s*:\s*(?:fatal )?error (?P<code>C\d+):\s*(?P<msg>.*)$", re.M)


def wine_path(p):
    return "Z:" + os.path.abspath(p).replace("/", "\\")


# Modules the original built with other options. Camera.c was a debug build (/Od) inside the
# optimised game: all 27 of its functions keep `push ebp; mov ebp,esp`, reload arguments from
# [ebp+8] at every use, and sit at unaligned addresses. /Od /Gy matched 12 of them unchanged.
MODULE_FLAGS = {
    "LegoRR/LegoCamera.cpp": "/Od /Gy /GX- /GR-",
    "Gods98/Animation.cpp": "/O2 /Gy /GX /GR-",
    "Gods98/Movie.cpp": "/O2 /Gy /GX /GR-",
    # counter pad totals (vc5_counter_pad.h) for modules whose own declarations tick differently
    "Gods98/3DSound.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=8020 /DVCM_STLPAD_Q=1714",
    "Gods98/Activities.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=8012 /DVCM_STLPAD_Q=1714",
    "Gods98/AnimClone.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=8092 /DVCM_STLPAD_Q=1806",
    "Gods98/Animation.cpp": "/O2 /Gy /GX /GR- /DVCM_STLPAD_P=8387 /DVCM_STLPAD_Q=1776",
    "Gods98/Bmp.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=7898 /DVCM_STLPAD_Q=1714",
    "Gods98/Compress.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=7879 /DVCM_STLPAD_Q=1714",
    "Gods98/Config.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=8123 /DVCM_STLPAD_Q=1714",
    "Gods98/Containers.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=8449 /DVCM_STLPAD_Q=1806",
    "Gods98/DirectDraw.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=8306 /DVCM_STLPAD_Q=1806",
    "Gods98/Draw.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=8309 /DVCM_STLPAD_Q=1806",
    "Gods98/Dxbug.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=7885 /DVCM_STLPAD_Q=1714",
    "Gods98/Errors.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=7899 /DVCM_STLPAD_Q=1714",
    "Gods98/Files.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=7992 /DVCM_STLPAD_Q=1714",
    "Gods98/Flic.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=8378 /DVCM_STLPAD_Q=1806",
    "Gods98/Fonts.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=8042 /DVCM_STLPAD_Q=1714",
    "Gods98/Graphics.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=8521 /DVCM_STLPAD_Q=1806",
    "Gods98/Images.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=8353 /DVCM_STLPAD_Q=1806",
    "Gods98/Init.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=8156 /DVCM_STLPAD_Q=1806",
    "Gods98/Input.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=8067 /DVCM_STLPAD_Q=1806",
    "Gods98/Keys.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=7881 /DVCM_STLPAD_Q=1714",
    "Gods98/Lws.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=8225 /DVCM_STLPAD_Q=1806",
    "Gods98/Lwt.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=7960 /DVCM_STLPAD_Q=1714",
    "Gods98/Main.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=8748 /DVCM_STLPAD_Q=1806",
    "Gods98/Materials.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=8090 /DVCM_STLPAD_Q=1806",
    "Gods98/Maths.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=7913 /DVCM_STLPAD_Q=1714",
    "Gods98/Memory.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=7879 /DVCM_STLPAD_Q=1714",
    "Gods98/Mesh.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=8218 /DVCM_STLPAD_Q=1806",
    "Gods98/MouseButtons.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=7886 /DVCM_STLPAD_Q=1714",
    "Gods98/Movie.cpp": "/O2 /Gy /GX /GR- /DVCM_STLPAD_P=8367 /DVCM_STLPAD_Q=1776",
    "Gods98/Registry.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=7892 /DVCM_STLPAD_Q=1714",
    "Gods98/Sound.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=8080 /DVCM_STLPAD_Q=1806",
    "Gods98/TextWindow.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=7913 /DVCM_STLPAD_Q=1714",
    "Gods98/Utils.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=7893 /DVCM_STLPAD_Q=1714",
    "Gods98/Viewports.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=8208 /DVCM_STLPAD_Q=1806",
    "Gods98/Wad.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=7884 /DVCM_STLPAD_Q=1714",
    "LegoRR/AITask.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=8617 /DVCM_STLPAD_Q=1806",
    "LegoRR/Advisor.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=8574 /DVCM_STLPAD_Q=1806",
    "LegoRR/Bubble.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=8590 /DVCM_STLPAD_Q=1806",
    "LegoRR/Building.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=8164 /DVCM_STLPAD_Q=1714",
    "LegoRR/Collision.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=8130 /DVCM_STLPAD_Q=1714",
    "LegoRR/Construction.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=8619 /DVCM_STLPAD_Q=1806",
    "LegoRR/Creature.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=8142 /DVCM_STLPAD_Q=1714",
    "LegoRR/Credits.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=7497 /DVCM_STLPAD_Q=1806",
    "LegoRR/DamageFont.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=8629 /DVCM_STLPAD_Q=1806",
    "LegoRR/Dependencies.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=8523 /DVCM_STLPAD_Q=1806",
    "LegoRR/Detail.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=8130 /DVCM_STLPAD_Q=1714",
    "LegoRR/Effects.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=8499 /DVCM_STLPAD_Q=1806",
    "LegoRR/ElectricFence.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=8543 /DVCM_STLPAD_Q=1806",
    "LegoRR/Encyclopedia.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=8632 /DVCM_STLPAD_Q=1806",
    "LegoRR/Erode.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=8552 /DVCM_STLPAD_Q=1806",
    "LegoRR/Fallin.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=8529 /DVCM_STLPAD_Q=1806",
    "LegoRR/Flocks.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=8130 /DVCM_STLPAD_Q=1714",
    "LegoRR/FrontEnd.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=8750 /DVCM_STLPAD_Q=1806",
    "LegoRR/HelpWindow.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=8541 /DVCM_STLPAD_Q=1806",
    "LegoRR/Info.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=8591 /DVCM_STLPAD_Q=1806",
    "LegoRR/Interface.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=8661 /DVCM_STLPAD_Q=1806",
    "LegoRR/Lego.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=9046 /DVCM_STLPAD_Q=1812",
    "LegoRR/LegoCamera.cpp": "/Od /Gy /GX- /GR- /DVCM_STLPAD_P=8859 /DVCM_STLPAD_Q=1721",
    "LegoRR/LegoObject.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=8835 /DVCM_STLPAD_Q=1808",
    "LegoRR/Lego_GameState.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=9083 /DVCM_STLPAD_Q=1806",
    "LegoRR/LightEffects.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=8544 /DVCM_STLPAD_Q=1806",
    "LegoRR/Loader.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=8452 /DVCM_STLPAD_Q=1806",
    "LegoRR/Map3D.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=8224 /DVCM_STLPAD_Q=1714",
    "LegoRR/MeshLOD.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=8110 /DVCM_STLPAD_Q=1714",
    "LegoRR/Message.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=8461 /DVCM_STLPAD_Q=1852",
    "LegoRR/NERPs.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=8704 /DVCM_STLPAD_Q=1806",
    "LegoRR/NERPs_Functions.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=8723 /DVCM_STLPAD_Q=1806",
    "LegoRR/ObjInfo.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=8214 /DVCM_STLPAD_Q=1714",
    "LegoRR/ObjectRecall.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=8219 /DVCM_STLPAD_Q=1714",
    "LegoRR/Objective.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=8763 /DVCM_STLPAD_Q=1806",
    "LegoRR/PTL.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=8522 /DVCM_STLPAD_Q=1806",
    "LegoRR/Panels.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=8618 /DVCM_STLPAD_Q=1806",
    "LegoRR/Pointer.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=8565 /DVCM_STLPAD_Q=1806",
    "LegoRR/Priorities.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=8543 /DVCM_STLPAD_Q=1806",
    "LegoRR/RadarMap.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=8688 /DVCM_STLPAD_Q=1806",
    "LegoRR/Rewards.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=8700 /DVCM_STLPAD_Q=1806",
    "LegoRR/Roof.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=8130 /DVCM_STLPAD_Q=1714",
    "LegoRR/Routing.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=8095 /DVCM_STLPAD_Q=1806",
    "LegoRR/SFX.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=8165 /DVCM_STLPAD_Q=1714",
    "LegoRR/ScrollInfo.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=8100 /DVCM_STLPAD_Q=1714",
    "LegoRR/SelectPlace.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=8485 /DVCM_STLPAD_Q=1806",
    "LegoRR/Smoke.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=8534 /DVCM_STLPAD_Q=1806",
    "LegoRR/SpiderWeb.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=8519 /DVCM_STLPAD_Q=1806",
    "LegoRR/Stats.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=8566 /DVCM_STLPAD_Q=1806",
    "LegoRR/Teleporter.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=8519 /DVCM_STLPAD_Q=1806",
    "LegoRR/Text.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=8555 /DVCM_STLPAD_Q=1806",
    "LegoRR/ToolTip.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=8620 /DVCM_STLPAD_Q=1806",
    "LegoRR/Upgrade.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=8499 /DVCM_STLPAD_Q=1806",
    "LegoRR/Vehicle.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=8178 /DVCM_STLPAD_Q=1714",
    "LegoRR/Water.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=8524 /DVCM_STLPAD_Q=1806",
    "LegoRR/Weapons.cpp": "/O2 /Gy /GX- /GR- /DVCM_STLPAD_P=8625 /DVCM_STLPAD_Q=1806",
}


# modules that define zero-filled globals: their shim keeps nullopt's declaration in a section of its own
NULLOPT_APART = (
    "Gods98/Config.cpp",
    "Gods98/Containers.cpp",
    "Gods98/Dxbug.cpp",
    "Gods98/Fonts.cpp",
    "Gods98/Memory.cpp",
    "Gods98/Mesh.cpp",
    "LegoRR/AITask.cpp",
    "LegoRR/Advisor.cpp",
    "LegoRR/Construction.cpp",
    "LegoRR/DamageFont.cpp",
    "LegoRR/Dependencies.cpp",
    "LegoRR/Effects.cpp",
    "LegoRR/ElectricFence.cpp",
    "LegoRR/Erode.cpp",
    "LegoRR/Fallin.cpp",
    "LegoRR/Flocks.cpp",
    "LegoRR/HelpWindow.cpp",
    "LegoRR/Info.cpp",
    "LegoRR/LegoObject.cpp",
    "LegoRR/Message.cpp",
    "LegoRR/NERPs.cpp",
    "LegoRR/ObjectRecall.cpp",
    "LegoRR/Objective.cpp",
    "LegoRR/Panels.cpp",
    "LegoRR/Pointer.cpp",
    "LegoRR/Priorities.cpp",
    "LegoRR/SFX.cpp",
    "LegoRR/ScrollInfo.cpp",
    "LegoRR/SelectPlace.cpp",
    "LegoRR/Teleporter.cpp",
    "LegoRR/Text.cpp",
)


def msvc_cmd(src, obj, lang="cpp", mod=None):
    vc = os.environ.get("VCMATCH_VC")
    if not vc:
        sys.exit("set VCMATCH_VC to the Visual C++ directory (the one with BIN/ and INCLUDE/)")
    flags = os.environ.get("VCMATCH_CFLAGS", "/O2 /Gy /GX- /GR-").split()
    key = "/" + mod if mod else src.replace("\\", "/").replace(".vcm-msvc.cpp", ".cpp")
    for m, f in MODULE_FLAGS.items():
        if key.endswith("/" + m):
            flags = f.split()
    incs = [os.path.join(vc, d) for d in ("INCLUDE", "include", "MFC/INCLUDE") if os.path.isdir(os.path.join(vc, d))]
    cl = next(os.path.join(vc, b, "CL.EXE") for b in ("BIN", "bin") if os.path.isdir(os.path.join(vc, b)))
    if lang == "c":  # a module's C sidecar (see sidecar()): plain C for VC5, no C++ compat header
        return (["wine", cl, "/nologo", "/c", "/TC"] + flags + ["/DNDEBUG", "/DWIN32"] +
                ["/I" + wine_path(LIVE_SRC)] + ["/I" + wine_path(i) for i in incs] +
                ["/Fo" + wine_path(obj), wine_path(src)])
    return (["wine", cl, "/nologo", "/c", "/TP"] + flags +
            ["/DNDEBUG", "/DWIN32", "/D_WINDOWS", "/D_USRDLL", "/D_GODS98COMPILE", "/D_GODS98_USEWAD_",
             "/I" + wine_path(TSRC), "/I" + wine_path(os.path.join(ROOT, "include/d3drm")),
             "/I" + wine_path(os.path.join(HERE, "vc5dx"))] +  # DirectX 6 headers (VC5 ships DirectX 3)
            ["/I" + wine_path(i) for i in incs] +
            ["/I" + wine_path(os.path.join(HERE, "vc5inc"))] +  # shims for headers newer than VC5's SDK
            ["/FI" + wine_path(os.path.join(HERE, "vc98compat_apart.h" if any(key.endswith("/" + m) for m in NULLOPT_APART) else "vc98compat.h")), "/Fo" + wine_path(obj), wine_path(src)])


MSVC_ENV = dict(os.environ, WINEPREFIX=os.path.join(ROOT, "tools/msvc/wineprefix"), WINEDEBUG="-all")
LIVE_SRC = os.path.join(ROOT, "src")


def sidecar(mod):
    """The module's C sidecar, `<Module>.vanilla.c`: the original C of functions C++ cannot
    express. The game is C; the tree is C++ (/TP). A function that returns a value on some paths
    and falls off the end on others (eax = whatever the last call left: Reward_HandleButtons,
    Level_GetCrystalCount) is legal C, but VC5's C++ rejects it (C2202, even with __asm), and an
    explicit return adds code. The sidecar is compiled with /TC beside the module and compared like
    it; each address keeps its best result, so the module's C++ version (the mod build's, and the
    neighbours' symbol counter) stays where it is. Only vcmatch reads it: the mod build compiles
    *.cpp. Functions carry the usual `// <LegoRR.exe @ADDR>` marker and declare what they use
    themselves (vanilla_c.h has the base typedefs); a wrong offset or prototype shows as a diff."""
    return os.path.join(LIVE_SRC, mod[:-4] + ".vanilla.c")


def sidecar_functions(mod):
    """base name -> address for the functions in the module's C sidecar."""
    p = sidecar(mod)
    if not os.path.exists(p):
        return {}
    return {f.qualname.split("::")[-1]: f.address
            for f in srcscan.scan(open(p, encoding="utf-8", errors="surrogateescape").read()) if f.address}


def build_c(mod, objdir, src=None):
    """Compile the module's C sidecar (or `src`); None when there is none."""
    src = src or sidecar(mod)
    if not os.path.exists(src) or not open(src, errors="replace").read().strip():
        return None
    obj = os.path.join(objdir, mod.replace("/", "_")[:-4] + ".vanilla.obj")
    if os.path.exists(obj):
        os.remove(obj)
    try:
        p = subprocess.run(msvc_cmd(src, obj, "c", mod), capture_output=True, text=True, errors="replace",
                           env=MSVC_ENV, timeout=COMPILE_TIMEOUT)
    except subprocess.TimeoutExpired:
        return {"obj": None, "error": "compiler timed out"}
    out = (p.stdout + p.stderr).replace("\r", "")
    if p.returncode == 0 and os.path.exists(obj):
        return {"obj": obj, "error": None}
    return {"obj": None, "error": out.strip()[-600:] or "compiler failed"}

COMPILERS = {
    "gcc98": {"cmd": lambda src, obj: [os.path.join(HERE, "gcc98.sh"), src, obj], "err": GCC_ERR, "env": None},
    "msvc": {"cmd": msvc_cmd, "err": MSVC_ERR, "env": MSVC_ENV},
}


# ---------------------------------------------------------------------------
# Build: compile each module; drop the functions the compiler rejects.

SCRATCH_RE = re.compile(r"\.vcm-|\.sp\d+\.cpp$")


def is_scratch_source(name):
    """Temporary copies of a module written next to it in the translated tree
    (`X.vcm-msvc.cpp`, `X.spN.cpp`). They are not modules: they carry the module's
    address markers and must not be compiled as separate modules."""
    return bool(SCRATCH_RE.search(name))


def module_list(only):
    mods = []
    for d in MODULE_DIRS:
        for dp, _, fs in os.walk(os.path.join(TSRC, d)):
            for f in fs:
                if f.endswith(".cpp") and not is_scratch_source(f):
                    mods.append(os.path.relpath(os.path.join(dp, f), TSRC))
    mods += [m for m in EXTRA_MODULES if os.path.exists(os.path.join(TSRC, m))]
    if only:
        mods = [m for m in mods if only in m]
    return sorted(mods)


def norm_path(p):
    p = p.strip()
    if p[:2].upper() == "Z:":
        p = p[2:].replace("\\", "/")
    p = os.path.normpath(os.path.join(TSRC, p)) if not os.path.isabs(p) else os.path.normpath(p)
    if not os.path.exists(p):  # the compiler reports paths case-insensitively (VC5 ships UPPERCASE headers)
        d, base = os.path.split(p)
        if os.path.isdir(d):
            for f in os.listdir(d):
                if f.lower() == base.lower():
                    return os.path.join(d, f)
    return p


GCC_MACRO_NOTE = re.compile(r"^(?P<file>[^:\n]+):(?P<line>\d+):(?:\d+:)? note: in expansion of macro")


def error_sites(err_re, out):
    """Errors as {file, line, msg, text}. GCC reports an error inside a macro at
    the #define; its 'in expansion of macro' notes name the use site, so the last
    of those wins. (MSVC reports the use site itself.)"""
    lines = out.split("\n")
    sites = []
    for i, l in enumerate(lines):
        e = err_re.match(l)
        if not e:
            continue
        site = {"file": e.group("file"), "line": int(e.group("line")), "msg": e.group("msg").strip(), "text": l}
        j = i + 1
        while j < len(lines) and not err_re.match(lines[j]):
            n = GCC_MACRO_NOTE.match(lines[j])
            if n:
                site["file"], site["line"] = n.group("file"), int(n.group("line"))
            elif ": note: " not in lines[j] and not lines[j].startswith(" "):
                break
            j += 1
        sites.append(site)
    return sites


SYNTAX_ERR = re.compile(r"\b(C2059|C2143|C2061|C2238|C2239|C2501|C2144|C2146)\b|syntax error|expected (?:';'|unqualified-id)")


LINE_DIRECTIVE = re.compile(r'^[ \t]*#[ \t]*line[ \t]+(\d+)[ \t]+"((?:[^"\\\\]|\\\\.)*)"', re.M)


def physical_line(text, file, line):
    """A compiler error after `#line N "F"` names F and a logical line; the physical line of
    the module it came from, or None. (Matched sources keep the original's #line directives so
    __LINE__/__FILE__ match: Files.cpp says "C:\\Dev\\...\\Files.c".)"""
    base = re.split(r"[\\\\/]", file.strip())[-1].lower()
    best = None
    for m in LINE_DIRECTIVE.finditer(text):
        if re.split(r"[\\\\/]", m.group(2).replace("\\\\", "\\"))[-1].lower() != base:
            continue
        start = int(m.group(1))
        if start <= line:
            phys = text.count("\n", 0, m.start()) + 2 + (line - start)  # the line after the directive is `start`
            if best is None or start >= best[0]:
                best = (start, phys)
    return best[1] if best else None


def stop_wine(cfg):
    """`wineserver -k` for this project's prefix only (other projects use their own)."""
    env = cfg.get("env") or {}
    if env.get("WINEPREFIX"):
        subprocess.run(["wineserver", "-k"], env=env, capture_output=True, timeout=60)


COMPILE_TIMEOUT = 240  # one compile of the largest module takes well under a minute


def build_module(mod, comp, objdir):
    cfg = COMPILERS[comp]
    src = os.path.join(TSRC, mod)
    work = src[:-4] + ".vcm-%s.cpp" % comp
    obj = os.path.join(objdir, mod.replace("/", "_")[:-4] + ".obj")
    text = open(src, encoding="utf-8", errors="surrogateescape").read()
    dropped = {}
    result = {"module": mod, "obj": None, "dropped": dropped, "error": None, "passes": 0}
    for _ in range(250):  # VC5 stops after a limited number of errors, so big modules need many passes
        result["passes"] += 1
        with open(work, "w", encoding="utf-8", errors="surrogateescape") as f:
            f.write(text)
        if os.path.exists(obj):
            os.remove(obj)
        try:
            # VC5 under Wine has hung for 12 minutes on one candidate, holding the bridge's lock
            p = subprocess.run(cfg["cmd"](work, obj), capture_output=True, text=True, errors="replace",
                               env=cfg["env"], timeout=COMPILE_TIMEOUT)
        except subprocess.TimeoutExpired:
            # no stop_wine here: the bridge runs compiles in parallel on one Wine server
            result["error"] = "compiler timed out after %d s" % COMPILE_TIMEOUT
            break
        out = (p.stdout + p.stderr).replace("\r", "")
        if p.returncode == 0 and os.path.exists(obj):
            result["obj"] = obj
            break
        funcs = srcscan.scan(text)
        here, elsewhere = [], []
        for e in error_sites(cfg["err"], out):
            if not os.path.exists(norm_path(e["file"])):
                phys = physical_line(text, e["file"], e["line"])
                if phys is not None:
                    e = dict(e, file=work, line=phys)
            (here if os.path.exists(norm_path(e["file"])) and os.path.samefile(norm_path(e["file"]), work) else elsewhere).append(e)
        if not here:
            result["error"] = (elsewhere[0]["text"] if elsewhere else out.strip()[-600:]) or "compiler failed"
            break
        to_drop = {}   # start offset -> (end offset, qualname or None, message)
        # After a syntax error the parser is out of step and blames the lines that
        # follow, so trust errors only up to (and including) the first syntax error;
        # the next pass shows what really fails after it.
        here.sort(key=lambda e: e["line"])
        cut = next((k for k, e in enumerate(here) if SYNTAX_ERR.search(e["text"])), None)
        if cut is not None:
            here = here[:cut + 1]
        for e in here:
            line = e["line"]
            f = next((f for f in funcs if f.line_start <= line <= f.line_end), None)
            if f is not None:
                to_drop.setdefault(f.sig_start, (f.body_close + 1, f.qualname,
                                                 "line %d: %s" % (line - f.line_start + 1, e["msg"])))
                continue
            # A namespace-scope declaration (an reference-build-only global, say): drop it;
            # the functions that use it fail on the next pass and drop in turn.
            st = srcscan.toplevel_statement(text, line)
            if st is None:
                result["error"] = "file scope: line %d: %s" % (line, e["msg"])
                break
            to_drop.setdefault(st[0], (st[1], None, "line %d: %s" % (line, e["msg"])))
        if result["error"]:
            break
        for start, (end, qual, msg) in sorted(to_drop.items(), reverse=True):
            if qual:
                dropped[qual] = msg
                text = srcscan.blank_range(text, start, end, qual)
            else:
                result.setdefault("dropped_decls", []).append(msg)
                text = srcscan.blank_range(text, start, end, "declaration")
    else:
        result["error"] = "did not converge"
    if os.path.exists(work):
        os.remove(work)
    return result


def repair_headers(comp):
    """Compile one TU that includes every header. Inline bodies the compiler
    rejects become plain declarations (nothing is linked, so callers still
    compile); anything else is recorded. Writes OUT/<comp>/headers.json."""
    cfg = COMPILERS[comp]
    headers = []
    for d in MODULE_DIRS:
        for dp, _, fs in os.walk(os.path.join(TSRC, d)):
            headers += [os.path.relpath(os.path.join(dp, f), TSRC) for f in fs if f.endswith((".h", ".hpp"))]
    tu = os.path.join(TSRC, "vcm_allheaders.cpp")
    with open(tu, "w") as f:
        f.write('#include "common.h"\n#include "legacy.h"\n')
        for h in sorted(headers):
            f.write('#include "%s"\n' % h)
    obj = os.path.join(OUT, comp, "vcm_allheaders.obj")
    report = {"declared": {}, "unfixed": []}
    for _ in range(25):
        try:
            p = subprocess.run(cfg["cmd"](tu, obj), capture_output=True, text=True, errors="replace", env=cfg["env"],
                               timeout=COMPILE_TIMEOUT)
        except subprocess.TimeoutExpired:
            # CL.EXE exited but Wine's server kept the output pipe open (2026-10-28: a full verify
            # waited 30 minutes); stop this prefix's Wine processes and try again
            stop_wine(cfg)
            continue
        sites = [e for e in error_sites(cfg["err"], (p.stdout + p.stderr).replace("\r", ""))]
        if p.returncode == 0 and not sites:
            break
        changed = False
        by_file = {}
        for e in sites:
            by_file.setdefault(norm_path(e["file"]), []).append(e)
        for path, errs in by_file.items():
            if not path.startswith(TSRC) or path == tu:
                continue
            text = open(path, encoding="utf-8", errors="surrogateescape").read()
            funcs = srcscan.scan(text)
            fix = {}
            for e in errs:
                f = next((f for f in funcs if f.line_start <= e["line"] <= f.line_end), None)
                if f is None:
                    rel = os.path.relpath(path, TSRC)
                    msg = "%s:%d: %s" % (rel, e["line"], e["msg"])
                    if msg not in report["unfixed"]:
                        report["unfixed"].append(msg)
                    continue
                fix.setdefault(f.sig_start, (f, e["msg"]))
            for _, (f, msg) in sorted(fix.items(), reverse=True):
                text = srcscan.to_declaration(text, f)
                report["declared"]["%s %s" % (os.path.relpath(path, TSRC), f.qualname)] = msg
                changed = True
            if fix:
                with open(path, "w", encoding="utf-8", errors="surrogateescape") as fh:
                    fh.write(text)
        if not changed:
            break
    os.remove(tu)
    json.dump(report, open(os.path.join(OUT, comp, "headers.json"), "w"), indent=1)
    print("headers: %d inline bodies reduced to declarations, %d errors outside functions"
          % (len(report["declared"]), len(report["unfixed"])))
    for u in report["unfixed"][:15]:
        print("  unfixed:", u[:200])


def cmd_build(args):
    objdir = os.path.join(OUT, args.compiler, "obj")
    os.makedirs(objdir, exist_ok=True)
    res = os.path.join(OUT, "resources")     # for "../../../resources/resource.h" in the translated tree
    os.makedirs(res, exist_ok=True)
    shutil.copy2(os.path.join(ROOT, "src/resource.h"), res)
    mods = module_list(args.only)
    results = {}
    with ThreadPoolExecutor(args.jobs) as ex:
        def both(m):
            r = build_module(m, args.compiler, objdir)
            if args.compiler == "msvc":
                r["c"] = build_c(m, objdir)
            return r
        for r in ex.map(both, mods):
            results[r["module"]] = r
            state = "ok" if r["obj"] else "FAILED"
            print("%-44s %-6s dropped %3d%s" % (r["module"], state, len(r["dropped"]),
                                               "" if r["obj"] else "  " + (r["error"] or "")[:100]))
    path = os.path.join(OUT, args.compiler, "build.json")
    if args.only and os.path.exists(path):
        old = json.load(open(path))
        old.update(results)
        results = old
    json.dump(results, open(path, "w"), indent=1, sort_keys=True)


# ---------------------------------------------------------------------------
# Names: what address does each symbol stand for?

def strip_params(s):
    depth = 0
    for i, c in enumerate(s):
        if c == "(" and depth == 0 and i > 0:
            return s[:i]
        if c == "<":
            depth += 1
        elif c == ">":
            depth -= 1
    return s


def msvc_demangle(sym):
    """?Name@NS2@NS1@@<sig> -> NS1::NS2::Name (plain names only); _Name / _Name@N -> Name.
    Constructors and destructors too: ??0Class@NS@@<sig> -> NS::Class::Class, ??1 -> ~Class."""
    if sym.startswith("??2@YAPAXI@Z"):
        return "operator_new"      # Ghidra's label for the exe's copy
    if sym.startswith("??3@YAXPAX@Z"):
        return "operator_delete"
    if sym.startswith("??_G") or sym.startswith("??_E"):  # scalar/vector deleting destructor
        parts = sym[4:].split("@@")[0].split("@")
        return "::".join(reversed(parts)) + "::`deleting destructor'"
    if sym.startswith("??0") or sym.startswith("??1"):
        parts = sym[3:].split("@@")[0].split("@")
        return "::".join(reversed(parts)) + "::" + ("~" if sym[2] == "1" else "") + parts[0]
    if sym.startswith("?"):
        if sym.startswith("??"):
            return None
        body = sym[1:].split("@@")[0]
        parts = body.split("@")
        return "::".join(reversed(parts))
    if sym.startswith("_"):
        return re.sub(r"@\d+$", "", sym[1:])
    if sym.startswith("@"):
        return re.sub(r"@\d+$", "", sym[1:])
    return sym


def gcc_demangle_all(names):
    names = list(names)
    if not names:
        return {}
    p = subprocess.run(["i686-w64-mingw32-c++filt"], input="\n".join(names), capture_output=True, text=True)
    out = p.stdout.split("\n")
    res = {}
    for n, d in zip(names, out):
        if d == n:
            d = n[1:] if n.startswith("_") else n
            d = re.sub(r"@\d+$", "", d)
        res[n] = strip_params(d)
    return res


class Names:
    def __init__(self):
        self._runtime_alias_lock = threading.Lock()
        self._runtime_aliases = None
        self.ghidra = {}      # address -> (name, size)
        self.ghidra_by_name = {}
        self._load_ghidra()
        self.func_addr = {}   # qualname -> address (our source)
        self.addr_func = {}   # address -> qualname
        self.by_base = {}     # base name -> set(addresses)
        self.data_addr = {}   # qualname-or-base -> address
        self._load_source()
        self._load_hooks()
        self._load_data()

    def _add_func(self, qual, addr):
        if addr not in self.ghidra:
            return  # a data marker that happens to sit above a function
        self.func_addr.setdefault(qual, addr)
        self.addr_func.setdefault(addr, qual)
        self.by_base.setdefault(qual.split("::")[-1], set()).add(addr)

    def _load_source(self):
        for dp, _, fs in os.walk(TSRC):
            for f in fs:
                if not f.endswith(".cpp") or is_scratch_source(f):
                    continue
                t = open(os.path.join(dp, f), encoding="utf-8", errors="replace").read()
                for fn in srcscan.scan(t):
                    if fn.address:
                        self._add_func(fn.qualname, fn.address)

    def _load_hooks(self):
        with open(HOOKS, newline="") as f:
            for r in csv.DictReader(f, delimiter="\t"):
                self._add_func(r["function"], int(r["address"], 16))

    def _load_data(self):
        p = os.path.join(os.path.dirname(TSRC), "symbols.tsv")
        for line in open(p).read().split("\n")[1:]:
            if line:
                name, addr, _ = line.split("\t")
                self.data_addr[name] = reference_of(int(addr, 16))
                self.data_addr.setdefault(name.split("::")[-1], reference_of(int(addr, 16)))

    def _load_ghidra(self):
        t = open(DUMP, encoding="utf-8", errors="replace").read()
        for m in re.finditer(r"^// (\S+)\n// addr 0x([0-9a-f]+)\s+entry \S+\s+size (\d+)", t, re.M):
            a = int(m.group(2), 16)
            self.ghidra[a] = (m.group(1), int(m.group(3)))
            self.ghidra_by_name.setdefault(m.group(1), a)

    def resolve(self, qual):
        """Address for a demangled symbol name, or None."""
        if qual.endswith("::`deleting destructor'"):  # Ghidra: Class___deletor
            cls = qual.split("::")[-2]
            return self.ghidra_by_name.get(cls + "___deletor")
        vm = re.search(r"(?:^|::)vcm_([0-9a-f]{8})$", qual)
        if vm:
            return reference_of(int(vm.group(1), 16))  # translate.py's name for a call by address
        if qual in self.func_addr:
            return self.func_addr[qual]
        if qual in self.data_addr:
            return self.data_addr[qual]
        base = qual.split("::")[-1]
        if len(self.by_base.get(base, ())) == 1:
            return next(iter(self.by_base[base]))
        if base in self.data_addr:
            return self.data_addr[base]
        # C runtime / exe-only names, as Ghidra labels them
        for cand in (base, base.lstrip("_"), "_" + base.lstrip("_"), "__" + base.lstrip("_")):
            if cand in self.ghidra_by_name:
                return self.ghidra_by_name[cand]
        return self.runtime_alias(base)

    # Compiler helpers the object calls by their internal names; the exe has the same code
    # under the name Ghidra gave it (VC5 emits `call _CIfmod` for fmod, `call __chkstk` for
    # big frames).
    HELPERS = {"_CIfmod": "fmod", "_chkstk": "_alloca4k",
               "_findfirst": "_findfirst32", "_findnext": "_findnext32"}  # VC5 names, Ghidra's labels

    def runtime_alias(self, base):
        """The exe's address for a C runtime function or GUID our object references by a name
        the exe's symbols don't have: compiler helpers (HELPERS), CRT functions whose address
        tables/runtime-aliases.tsv gives (legacy.h's `__inline T malloc(...)`: Ghidra
        labels 0x48de90 Mem_Alloc), and GUIDs found in the exe by their bytes (DEFINE_GUID
        in the DirectX headers). Without these, identical code was reported reloc-diff."""
        if self._runtime_aliases is None:
            with self._runtime_alias_lock:
                if self._runtime_aliases is None:
                    rt = {}
                    for k, v in self.HELPERS.items():
                        if v in self.ghidra_by_name:
                            rt[k.lstrip("_")] = self.ghidra_by_name[v]
                    try:
                        with open(os.path.join(ROOT, "tables/runtime-aliases.tsv"), newline="") as f:
                            for r in csv.DictReader(f, delimiter="\t"):
                                rt.setdefault(r["name"], int(r["reference_addr"], 16))
                    except OSError:
                        pass
                    guids = {}
                    for h in glob.glob(os.path.join(HERE, "vc5dx", "*.h")) + glob.glob(os.path.join(HERE, "vc5inc", "*.h")):
                        for m in re.finditer(r"DEFINE_GUID\(\s*(\w+)\s*,([^)]*)\)", open(h, errors="replace").read()):
                            parts = [int(x, 16) for x in re.findall(r"0x[0-9a-fA-F]+", m.group(2))]
                            if len(parts) == 11:
                                guids[m.group(1)] = struct.pack("<IHH8B", *parts)
                    self._runtime_aliases = (rt, guids)
        rt, guids = self._runtime_aliases
        key = base.lstrip("_")
        if key in rt:
            return rt[key]
        if key.startswith("CI") and key[2:] in self.ghidra_by_name:  # _CIacos -> acos etc.
            return self.ghidra_by_name[key[2:]]
        if base in guids:
            hits = find_in_exe(guids[base])
            if hits is None:
                hit = guid_table().get(base)
                hits = [hit] if hit is not None else []
            if len(hits) == 1:
                rt[key] = hits[0]
                return hits[0]
        return None


# ---------------------------------------------------------------------------
# Compare

_EXE_BYTES = None
_REFERENCE = None


def reference_of(addr):
    """Reference-executable address for a LegoRR.exe address written in the source."""
    global _REFERENCE
    if _REFERENCE is None:
        import csv as _csv
        p = os.path.join(ROOT, "tables", "reference-addresses.tsv")
        with open(p, newline="") as f:
            _REFERENCE = {int(r["legorr_addr"], 16): int(r["reference_addr"], 16)
                          for r in _csv.DictReader(f, delimiter="\t")}
    return _REFERENCE.get(addr, addr)

_GUID_TABLE = None


def guid_table():
    """GUID addresses in the reference exe, from the address table (used when the exe is absent)."""
    global _GUID_TABLE
    if _GUID_TABLE is None:
        path = os.path.join(ROOT, "tables/reference-exe-guid-addresses.tsv")
        with open(path, newline="") as f:
            _GUID_TABLE = {r["name"]: int(r["address"], 16) for r in csv.DictReader(f, delimiter="\t")}
    return _GUID_TABLE


def need_exe(what):
    if not os.path.exists(EXE):
        sys.exit("%s compares with the reference executable (VCMATCH_REFERENCE_EXE), which is not set (it is optional; "
                 "stock_compare_existing.py checks against the disc executable without it)" % what)


def find_in_exe(needle):
    """Virtual addresses where `needle` occurs in the exe's sections."""
    global _EXE_BYTES
    if _EXE_BYTES is None and not os.path.exists(EXE):
        return None     # no the reference exe: the caller uses the address table
    if _EXE_BYTES is None:
        pe = binfmt.PE(EXE)
        _EXE_BYTES = [(pe.image_base + vaddr, pe.data[rawptr:rawptr + rawsize])
                      for _, vaddr, _, rawptr, rawsize in pe.sections]
    out = []
    for va, data in _EXE_BYTES:
        i = data.find(needle)
        while i >= 0:
            out.append(va + i)
            i = data.find(needle, i + 1)
    return out


def s32(b):
    return struct.unpack("<i", b)[0]


def u32(b):
    return struct.unpack("<I", b)[0]


def looks_like_string(b):
    end = b.find(b"\0")
    return end > 0 and all(32 <= c < 127 or c in (9, 10, 13) for c in b[:end])


def compare_function(addr, sym, sec, coff, demangled, names, pe, imports_by_name,
                     symbol_extent=False):
    extent = getattr(coff, "function_extent", None)
    func_start, func_end = extent(sym, sec) if symbol_extent and extent else (0, len(sec.data))
    code = sec.data[func_start:func_end]
    relocs = [(off - func_start, si, ty) for off, si, ty in sec.relocs
              if func_start <= off < func_end]
    n = len(code)
    gsize = names.ghidra.get(addr, (None, 0))[1]
    # Section padding past the function's end (nop/int3 fill) is not code.
    while n > gsize and code[n - 1] in (0x90, 0xCC):
        n -= 1
    exe = pe.read(addr, max(n, gsize))
    if exe is None:
        return {"status": "missing", "note": "address not in exe"}
    mask = bytearray(n)
    byte_exact = bytearray(n)
    patched = bytearray(code[:n])  # our bytes with relocations filled in, for display
    notes = []
    data_soft_refs = []
    data_soft = 0
    reloc_bad = []
    unresolved = []  # references to things the exe does not have: never a match
    targets_ours, targets_exe = [], []
    for off, si, ty in relocs:
        if off + 4 > n:
            continue
        for k in range(4):
            mask[off + k] = 1
        patched[off:off + 4] = exe[off:off + 4]  # default: show the exe's value
        tsym = coff.symbols.get(si)
        field_obj = code[off:off + 4]
        field_exe = exe[off:off + 4]
        if ty == binfmt.REL_I386_REL32:
            actual = (addr + off + 4 + s32(field_exe)) & 0xFFFFFFFF
            addend = s32(field_obj)
        elif ty in (binfmt.REL_I386_DIR32, binfmt.REL_I386_DIR32NB):
            actual = u32(field_exe)
            addend = s32(field_obj)
        else:
            notes.append("reloc type %#x at +%#x" % (ty, off))
            continue
        tname = tsym.name if tsym else "?"
        # Where does the symbol live?
        dn = demangled.get(tname, tname)
        defined_data = (tsym is not None and tsym.section > 0
                        and not (coff.sections[tsym.section].flags & binfmt.IMAGE_SCN_CNT_CODE))
        if (tsym and tsym.section > 0 and coff.sections[tsym.section] is sec
                and func_start <= tsym.value < func_end):
            expected = addr + (tsym.value - func_start) + addend  # local label in this function
        elif tsym and tsym.section > 0 and coff.sections[tsym.section] is sec:
            resolved = None
            if symbol_extent and tsym.is_function:
                target_start, target_end = coff.function_extent(tsym, sec)
                target_code = sec.data[target_start:target_end]
                target_va = addr + (tsym.value - func_start)
                target_relocs = [(ro, rs, rt) for ro, rs, rt in sec.relocs
                                 if target_start <= ro and ro + 4 <= target_end]
                # A packed static helper can be anchored by its section-relative
                # position only when its complete non-relocation instruction body
                # independently matches the bytes at that inferred stock address.
                if target_code and not target_relocs:
                    have = pe.read(target_va, len(target_code))
                    text_section = any(name.lower() == ".text"
                                       and va <= target_va - pe.image_base
                                       and target_va - pe.image_base + len(target_code) <= va + size
                                       for name, va, size, _rp, _rs in pe.sections)
                    if text_section and have == target_code:
                        resolved = target_va
            if resolved is None:
                resolver = getattr(names, "resolve_reference", None)
                resolved = resolver(dn, addr, off) if resolver else names.resolve(dn)
            if resolved is None:
                unresolved.append("+%#x %s unresolved (same-section function)" % (off, dn))
                continue
            expected = resolved + addend
        elif tsym and (tsym.section == -1 or tname == "__except_list"):
            # absolute symbols; __except_list is the CRT's absolute 0 (fs:[0], the EH chain head)
            expected = (tsym.value + addend) & 0xFFFFFFFF
        elif (tsym and tsym.section > 0 and tsym.storage in (3, 6)
              and coff.sections[tsym.section].flags & binfmt.IMAGE_SCN_CNT_CODE):
            # A label in another code section of ours: /GX functions' EH handler stubs
            # ($L: `mov eax, $T; jmp ___CxxFrameHandler`), placed far away in the exe. Equal if
            # the stub's bytes are, relocation fields aside. Prefer a known exact stock
            # address (including an already verified archive member) so the relocation bytes
            # can count strictly; use body-only evidence only while its address is unknown.
            resolver = getattr(names, "resolve_reference", None)
            resolved = resolver(dn, addr, off) if resolver else names.resolve(dn)
            if resolved is not None:
                expected = resolved + addend
            else:
                csec = coff.sections[tsym.section]
                start = tsym.value + addend
                end = len(csec.data)
                for other in coff.symbols.values():
                    if other.section == tsym.section and start < other.value < end:
                        end = other.value
                ours = bytearray(csec.data[start:min(end, start + 64)])
                have = pe.read(actual, len(ours))
                for o2, _, _ in csec.relocs:
                    for k in range(4):
                        if 0 <= o2 - start + k < len(ours):
                            ours[o2 - start + k] = have[o2 - start + k] if have else 0
                if ours and have == bytes(ours):
                    data_soft += 1
                    data_soft_refs.append("+%#x code label %s at %#x" % (off, tname, actual))
                else:
                    reloc_bad.append("+%#x code label %s differs" % (off, tname))
                continue
        elif tname.startswith("__imp_"):
            expected = imports_by_name.get(re.sub(r"@\d+$", "", tname[6:]).lstrip("_"))
            if expected is None:
                unresolved.append("+%#x import %s unresolved" % (off, tname))
                continue
            expected += addend
        elif dn and not (tsym and tsym.storage == 3):
            resolver = getattr(names, "resolve_reference", None)
            resolved = resolver(dn, addr, off) if resolver else names.resolve(dn)
            if resolved is None:
                unresolved.append("+%#x %s unresolved (no such symbol in the exe)" % (off, dn))
                continue
            expected = resolved + addend                  # a named function or exe global
        elif defined_data:
            # Data this object defines (string/float literals, tables): compare contents.
            dsec = coff.sections[tsym.section]
            start = tsym.value + addend
            archive_data_map = getattr(names, "archive_data_addr", {})
            data_resolver = getattr(names, "resolve_data_reference", None)
            resolved_data = data_resolver(dn or tname, addr, off) if data_resolver else None
            if resolved_data is None:
                resolved_data = archive_data_map.get(dn or tname)
            if resolved_data is not None:
                expected = resolved_data + addend
            else:
                if tname.startswith("??_7") and addend == 0:
                    # A vftable we emit: its entries are relocations to the virtual methods. Equal
                    # if every entry points where the exe's table at `actual` points.
                    ents = sorted((o, s2) for o, s2, _ in dsec.relocs if o >= start)
                    ok = bool(ents)
                    for o, s2 in ents:
                        fs = coff.symbols.get(s2)
                        fa = names.resolve(demangled.get(fs.name, fs.name) or "") if fs else None
                        have = pe.read(actual + o - start, 4)
                        if fa is None or have is None or u32(have) != fa:
                            ok = False
                            break
                    if ok:
                        data_soft += 1
                    else:
                        reloc_bad.append("+%#x vftable %s differs" % (off, tname))
                    continue
                if dsec.flags & 0x80:
                    # Uninitialised (.bss): accept only a content match until a section
                    # layout map resolves the symbol address exactly.
                    end = dsec.size
                    for other in coff.symbols.values():
                        if other.section == tsym.section and tsym.value < other.value < end:
                            end = other.value
                    size = max(1, min(end - start, 64))
                    have = pe.read(actual, size)
                    if have == b"\0" * size or pe.zero_fill(actual, size):
                        data_soft += 1
                        data_soft_refs.append("+%#x zero data %s at %#x (%d bytes)" % (off, dn, actual, size))
                    else:
                        unresolved.append("+%#x %s is data the exe does not have" % (off, dn))
                    continue
                # The literal ends at the next symbol in its section (or the section end):
                # a 4-byte float must not be compared together with whatever follows it.
                end = len(dsec.data)
                for other in coff.symbols.values():
                    if other.section == tsym.section and tsym.value < other.value < end:
                        end = other.value
                want = dsec.data[start:min(end, start + 64)]
                if looks_like_string(want):
                    want = want[:want.find(b"\0") + 1]
                else:
                    want = want[:8]
                    # A float followed by alignment padding (the next literal is an 8-aligned
                    # double): the exe may keep something else in those 4 bytes. A nonzero double
                    # never has its high 4 bytes all zero, so this is a 4-byte literal.
                    if len(want) == 8 and want[4:] == b"\0\0\0\0":
                        want = want[:4]
                have = pe.read(actual, len(want)) if want else None
                if want and have == want:
                    data_soft += 1
                    data_soft_refs.append("+%#x data %s at %#x (%s)" % (off, dn, actual, want.hex()))
                else:
                    reloc_bad.append("+%#x data %s differs" % (off, dn))
                continue
        else:
            unresolved.append("+%#x %s unresolved (no such symbol in the exe)" % (off, dn))
            continue
        if ty == binfmt.REL_I386_REL32:
            # COFF REL32: target = S + field - (P + 4) in MSVC; GNU as stores -4.
            if expected != actual and expected + 4 == actual:
                expected += 4
        val = expected - (addr + off + 4) if ty == binfmt.REL_I386_REL32 else expected
        encoded = struct.pack("<I", val & 0xFFFFFFFF)
        patched[off:off + 4] = encoded
        # Count relocation bytes only when the stock-linked address is identical.
        # Data-soft and unresolved references intentionally stay non-matches.
        if off + 4 <= min(n, gsize) and encoded == exe[off:off + 4]:
            byte_exact[off:off + 4] = b"\x01" * 4
        targets_ours.append(expected & 0xFFFFFFFF)
        targets_exe.append(actual)
        if (expected & 0xFFFFFFFF) != actual:
            want = names.addr_func.get(expected) or names.ghidra.get(expected, ("%#x" % expected,))[0]
            have = names.addr_func.get(actual) or names.ghidra.get(actual, ("%#x" % actual,))[0]
            reloc_bad.append("+%#x %s: exe has %s, we have %s" % (off, demangled.get(tname, tname), have, want))
    # Non-relocated code bytes can be counted independently, even in a function
    # whose remaining instructions or references differ. Bytes missing from the
    # compiled function stay zero, so a shortened function cannot inflate the score.
    for i in range(min(n, gsize)):
        if not mask[i] and code[i] == exe[i]:
            byte_exact[i] = 1
    byte_matches = sum(byte_exact[:min(n, gsize)])
    diff_at = None
    ndiff = 0
    for i in range(n):
        if not mask[i] and code[i] != exe[i]:
            ndiff += 1
            if diff_at is None:
                diff_at = i
    res = {"size": n, "exe_size": gsize, "byte_matches": byte_matches,
           "byte_total": gsize, "notes": notes[:6], "data_soft_refs": data_soft_refs,
           "_patched": bytes(patched)}
    if diff_at is not None or (gsize and n < gsize):
        res["status"] = "diff"
        res["first_diff"] = diff_at if diff_at is not None else n
        res["diff_bytes"] = ndiff
    elif reloc_bad and sorted(targets_ours) == sorted(targets_exe):
        # Same symbols, different order (e.g. struct fields stored in another
        # sequence): a code-shape difference, not a wrong target.
        res["status"] = "diff"
        res["first_diff"] = min(int(r.split()[0][1:], 16) for r in reloc_bad)
        res["diff_bytes"] = 0
        res["relocs"] = ["same targets, different order"] + reloc_bad[:4]
    elif reloc_bad:
        res["status"] = "reloc-diff"
        res["relocs"] = reloc_bad
    elif unresolved:
        res["status"] = "reloc-diff"
        res["relocs"] = unresolved
    else:
        res["status"] = "match-data" if data_soft else "match"
    if reloc_bad and res["status"] == "diff":
        res["relocs"] = reloc_bad[:6]
    return res


def cmd_compare(args):
    base = os.path.join(OUT, args.compiler)
    build = json.load(open(os.path.join(base, "build.json")))
    names = Names()
    pe = binfmt.PE(EXE)
    imports_by_name = {}
    for va, full in pe.imports.items():
        imports_by_name.setdefault(full.split("!")[1], va)

    rows = {}
    nocompile = {}
    for mod, r in build.items():
        for qual, msg in r["dropped"].items():
            nocompile[qual] = (mod, msg)
        if not r["obj"]:
            # whole module failed: every marked function in it is nocompile
            t = open(os.path.join(TSRC, mod), encoding="utf-8", errors="replace").read()
            for f in srcscan.scan(t):
                if f.address:
                    nocompile.setdefault(f.qualname, (mod, "module failed: " + (r["error"] or "")))
            continue
        coff = binfmt.Coff(r["obj"])
        syms = list(coff.symbols.values())
        if args.compiler == "msvc":
            dem = {s.name: msvc_demangle(s.name) for s in syms}
        else:
            dem = gcc_demangle_all({s.name for s in syms})
        for sym, sec in coff.defined_functions():
            qual = dem.get(sym.name)
            if not qual:
                continue
            addr = names.func_addr.get(qual)
            if addr is None:
                continue
            res = compare_function(addr, sym, sec, coff, dem, names, pe, imports_by_name)
            patched = res.pop("_patched")
            if res["status"] == "diff" and patched is not None:
                res["ours_hex"] = bytes(patched).hex()  # relocations resolved to exe targets (scripts/vcmatch/triage.py)
            res.update({"module": mod, "name": qual})
            # Two functions at one address (the reference build's mod replacement next to the original, e.g.
            # SFX_Current_/SFX_Random_GetSound3DHandle): the address matches if either does.
            if addr in rows and RANK.get(rows[addr]["status"], 9) <= RANK.get(res["status"], 9):
                continue
            rows[addr] = res
        c = r.get("c")
        if c and c.get("obj"):
            ccoff = binfmt.Coff(c["obj"])
            cdem = {s.name: msvc_demangle(s.name) for s in ccoff.symbols.values()}
            cfuncs = sidecar_functions(mod)
            for sym, sec in ccoff.defined_functions():
                addr = cfuncs.get(cdem.get(sym.name))
                if addr is None:
                    continue
                res = compare_function(addr, sym, sec, ccoff, cdem, names, pe, imports_by_name)
                patched = res.pop("_patched")
                if res["status"] == "diff" and patched is not None:
                    res["ours_hex"] = bytes(patched).hex()
                res.update({"module": mod, "name": names.addr_func.get(addr, cdem.get(sym.name))})
                if addr in rows and RANK.get(rows[addr]["status"], 9) <= RANK.get(res["status"], 9):
                    continue
                rows[addr] = res
    for qual, addr in names.func_addr.items():
        if addr in rows:
            continue
        if qual in nocompile:
            mod, msg = nocompile[qual]
            rows[addr] = {"status": "nocompile", "module": mod, "name": qual, "error": msg}
    for addr, qual in names.addr_func.items():
        if addr not in rows and addr < 0x48DBE0:
            rows[addr] = {"status": "missing", "module": "", "name": qual}

    with open(os.path.join(base, "results.tsv"), "w") as f:
        f.write("address\tstatus\tname\tmodule\tsize\texe_size\tdetail\n")
        for addr in sorted(rows):
            r = rows[addr]
            detail = r.get("error") or "; ".join(r.get("relocs", []) or [])
            if r["status"] == "diff":
                detail = "first diff +%#x, %d bytes differ; %s" % (r["first_diff"], r["diff_bytes"], detail)
            f.write("%08x\t%s\t%s\t%s\t%s\t%s\t%s\n" % (addr, r["status"], r["name"], r["module"],
                                                        r.get("size", ""), r.get("exe_size", "") or "", detail))
    json.dump({"%08x" % a: r for a, r in rows.items()}, open(os.path.join(base, "results.json"), "w"), indent=0)
    write_summary(base, rows)


RANK = {"match": 0, "match-data": 1, "reloc-diff": 2, "diff": 3}


def write_summary(base, rows):
    from collections import Counter
    c = Counter(r["status"] for r in rows.values())
    lines = ["functions: %d" % len(rows)]
    for k in ("match", "match-data", "reloc-diff", "diff", "nocompile", "missing"):
        lines.append("  %-11s %5d" % (k, c.get(k, 0)))
    errs = Counter()
    for r in rows.values():
        if r["status"] == "nocompile":
            e = re.sub(r"line \d+: ", "", r.get("error", ""))
            e = re.sub(r"‘[^’]*’|'[^']*'", "X", e)
            errs[e[:90]] += 1
    if errs:
        lines.append("top nocompile reasons:")
        for e, k in errs.most_common(15):
            lines.append("  %4d  %s" % (k, e))
    s = "\n".join(lines)
    open(os.path.join(base, "summary.txt"), "w").write(s + "\n")
    print(s)


# ---------------------------------------------------------------------------
# Show

def disasm(code, vma):
    import tempfile
    with tempfile.NamedTemporaryFile(suffix=".bin", delete=False) as t:
        t.write(code)
    p = subprocess.run(["objdump", "-D", "-b", "binary", "-mi386", "-Mintel", "--adjust-vma=%#x" % vma, t.name],
                       capture_output=True, text=True)
    os.unlink(t.name)
    out = []
    for line in p.stdout.split("\n"):
        m = re.match(r"\s*([0-9a-f]+):\t([0-9a-f ]+)\t(.*)", line)
        if m:
            out.append("%5x  %s" % (int(m.group(1), 16) - vma, re.sub(r"\s+", " ", m.group(3)).strip()))
    return out


def cmd_show(args):
    base = os.path.join(OUT, args.compiler)
    res = json.load(open(os.path.join(base, "results.json")))
    key = args.what.lower().replace("0x", "")
    hit = res.get(key.zfill(8)) and key.zfill(8)
    if not hit:
        hits = [a for a, r in res.items() if r["name"].split("::")[-1] == args.what or r["name"] == args.what]
        if not hits:
            sys.exit("not found: " + args.what)
        hit = hits[0]
    r = res[hit]
    print("%s %s [%s] %s" % (hit, r["name"], r["status"], r.get("error", "")))
    for x in r.get("relocs", []) or []:
        print("  reloc:", x)
    if r["status"] in ("nocompile", "missing"):
        return
    build = json.load(open(os.path.join(base, "build.json")))
    coff = binfmt.Coff(build[r["module"]]["obj"])
    syms = list(coff.symbols.values())
    dem = {s.name: msvc_demangle(s.name) for s in syms} if args.compiler == "msvc" else gcc_demangle_all({s.name for s in syms})
    for sym, sec in coff.defined_functions():
        if dem.get(sym.name) == r["name"]:
            break
    else:
        sys.exit("symbol not in object")
    addr = int(hit, 16)
    pe = binfmt.PE(EXE)
    names = Names()
    imports_by_name = {}
    for va, full in pe.imports.items():
        imports_by_name.setdefault(full.split("!")[1], va)
    cmp = compare_function(addr, sym, sec, coff, dem, names, pe, imports_by_name)
    ours = disasm(cmp["_patched"], addr)
    theirs = disasm(pe.read(addr, max(cmp["size"], r.get("exe_size") or 0)), addr)
    w = 56
    print("%-*s | %s" % (w, "ours (" + args.compiler + ")", "exe"))
    for i in range(max(len(ours), len(theirs))):
        a = ours[i] if i < len(ours) else ""
        b = theirs[i] if i < len(theirs) else ""
        flag = " " if a.split("  ", 1)[-1] == b.split("  ", 1)[-1] else "*"
        print("%-*s %s %s" % (w, a[:w], flag, b))


def cmd_translate(args):
    """Translate all inputs, but optionally replace only named generated files.

    Translation needs tree-wide declarations and enum state, so it still runs against
    the complete input tree in a temporary directory. Selective copy-back keeps
    stock-shaped edits in unrelated generated modules intact.
    """
    translator = os.path.join(HERE, "translate.py")
    if not args.translate_only:
        subprocess.run([sys.executable, translator, "--out", os.path.join(OUT, args.compiler)], check=True)
        repair_headers(args.compiler)
        return

    selected = []
    for rel in args.translate_only:
        rel = os.path.normpath(rel.replace("\\", "/"))
        if os.path.isabs(rel) or rel == ".." or rel.startswith("../"):
            sys.exit("--translate-only must name a path inside the generated source tree")
        if rel not in selected:
            selected.append(rel)

    with tempfile.TemporaryDirectory(prefix="vcmatch-translate-") as tmp:
        subprocess.run([sys.executable, translator, "--out", tmp], check=True)
        translated = os.path.join(tmp, "src")
        for rel in selected:
            src = os.path.join(translated, rel)
            dst = os.path.join(TSRC, rel)
            if os.path.isfile(src):
                os.makedirs(os.path.dirname(dst), exist_ok=True)
                shutil.copy2(src, dst)
            elif os.path.exists(dst):
                os.remove(dst)
        for name in ("symbols.tsv", "translate.log"):
            shutil.copy2(os.path.join(tmp, name), os.path.join(OUT, args.compiler, name))

    if any(rel.endswith((".h", ".hpp")) for rel in selected):
        repair_headers(args.compiler)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("command", choices=("run", "translate", "build", "compare", "show", "summary"))
    ap.add_argument("what", nargs="?")
    ap.add_argument("--compiler", default=os.environ.get("VCMATCH_COMPILER", "msvc"), choices=sorted(COMPILERS))
    ap.add_argument("--jobs", type=int, default=4)
    ap.add_argument("--only")
    ap.add_argument("--translate-only", action="append",
                    help="translate from the full source tree, but replace only this generated file (repeatable)")
    args = ap.parse_intermixed_args()
    global TSRC
    TSRC = os.path.join(OUT, args.compiler, "src")
    if args.command == "run":
        subprocess.run([sys.executable, os.path.join(HERE, "translate.py"), "--out",
                        os.path.join(OUT, args.compiler)], check=True)
        repair_headers(args.compiler)
        cmd_build(args)
        if os.path.exists(EXE):
            cmd_compare(args)
        else:
            print("no reference executable (VCMATCH_REFERENCE_EXE): skipped that comparison; "
                  "run stock_compare_existing.py to check against the disc executable")
    elif args.command == "translate":
        cmd_translate(args)
    elif args.command == "build":
        cmd_build(args)
    elif args.command == "compare":
        need_exe("compare")
        cmd_compare(args)
    elif args.command == "show":
        need_exe("show")
        cmd_show(args)
    elif args.command == "summary":
        print(open(os.path.join(OUT, args.compiler, "summary.txt")).read())


if __name__ == "__main__":
    main()
