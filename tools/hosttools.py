"""Where the project's helper programs live on this host, and how to start them.

Windows runs everything directly. On Linux and macOS the native tools (dtk, objdiff-cli) have no `.exe`
suffix and the Metrowerks compilers are Windows programs, so they are started through a wrapper: the wibo
that `configure.py` downloads to build/tools/wibo, or whatever `RS2_WRAPPER` names (for example `wine`).

Used by tools/fmatch.py, tools/classgen.py and tools/relink/compile_all.py so that none of them spell out
a Windows path themselves.
"""
import os
import shlex
import shutil
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
BUILD_TOOLS = ROOT / "build" / "tools"
COMPILERS = ROOT / "build" / "compilers"

IS_WINDOWS = os.name == "nt"
EXE = ".exe" if IS_WINDOWS else ""


def native_tool(name):
    """A program built for this host that configure.py puts in build/tools (objdiff-cli, dtk)."""
    return BUILD_TOOLS / (name + EXE)


def dtk():
    """The patched decomp-toolkit of docs/SETUP.md if it was built, else the one configure.py downloads."""
    own = ROOT / "tools_bin" / ("dtk" + EXE)
    return own if own.exists() else native_tool("dtk")


_wrapper = None


def wrapper():
    """Command prefix that runs a Windows program: [] on Windows, else RS2_WRAPPER, build/tools/wibo,
    or a wibo / wine found on PATH. Exits with an explanation when there is none."""
    global _wrapper
    if _wrapper is None:
        if IS_WINDOWS:
            _wrapper = []
        elif os.environ.get("RS2_WRAPPER"):
            _wrapper = shlex.split(os.environ["RS2_WRAPPER"])
        elif (BUILD_TOOLS / "wibo").exists():
            _wrapper = [str(BUILD_TOOLS / "wibo")]
        else:
            found = shutil.which("wibo") or shutil.which("wine")
            if not found:
                sys.exit("No way to run the Windows compilers: build/tools/wibo is missing (run configure.py "
                         "and ninja first) and neither wibo nor wine is on PATH. Set RS2_WRAPPER to override.")
            _wrapper = [found]
    return list(_wrapper)


def mwcc(version):
    """Command prefix for the Metrowerks C/C++ compiler of one version folder, e.g. mwcc("Wii/1.1")."""
    return wrapper() + [str(COMPILERS / version / "mwcceppc.exe")]
