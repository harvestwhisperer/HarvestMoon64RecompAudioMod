# PyInstaller spec for the HM64 Recomp Music Tool.
#
# Build a standalone executable (run on the OS you want the exe for --
# PyInstaller does not cross-compile):
#
#     pip install pyinstaller mido
#     cd tools/hm64_music_tool
#     pyinstaller hm64_music_tool.spec
#

import os
from PyInstaller.utils.hooks import collect_submodules

HERE = SPECPATH  # directory containing this spec (tools/hm64_music_tool)
MUSIC_TOOLS = os.path.abspath(os.path.join(HERE, "..", "..", "hm64-decomp",
                                           "tools", "modding", "music"))
if not os.path.isdir(MUSIC_TOOLS):
    raise SystemExit(
        f"Converter source not found at {MUSIC_TOOLS}. Initialize the hm64-decomp "
        "submodule (`git submodule update --init`) before building the exe."
    )

hidden = collect_submodules("mido")

hidden += [
    "common", "conversion", "library",
    "converter", "parser", "sequence", "typedefs",
    "constants", "controller_source", "optimization", "config",
]

a = Analysis(
    ["gui.py"],
    pathex=[HERE, MUSIC_TOOLS],
    binaries=[],
    datas=[],
    hiddenimports=hidden,
    hookspath=[],
    runtime_hooks=[],
    excludes=["numpy", "PIL"],  # not needed by the music converter
    noarchive=False,
)
pyz = PYZ(a.pure)

exe = EXE(
    pyz,
    a.scripts,
    a.binaries,
    a.datas,
    [],
    name="hm64-music-tool",
    debug=False,
    strip=False,
    upx=True,
    console=False,        # windowed GUI; set True to see a console for debugging
    disable_windowed_traceback=False,
)
