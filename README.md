# Harvest Moon 64 Recomp Custom Audo Mod

This is a multi-module repository for the custom music mod for the Harvest Moon 64 Recomp project. It contains the C code patches, the static library for the mod, and a GUI tool for converting MIDI data to the `seq` format used by the Harvest Moon 64 audio engine.

Layout:
- `/src`: contains the recomp patches for hooking into the audio engine and playing mod-loaded songs
- `/native`: the static library used by the mod to load sqq files from disk 
- `/hm64_music_tool`: the GUI for converting input MIDI files to seq files and updating the mod's library file


### Mod structure

```
src/custom_music.c         at boot: reads music/library.txt via the music_loader
                                native library, loads each .seq into a mod-side
                                sequence table (slot i = the i-th file), then
                                applies the mod-menu choices by editing the game's
                                sequenceRomAddresses table: built-in songs are
                                replaced in place, and songs chosen for maps go in
                                its empty entries (41-63). Patches:
                                  - nuAuStlSeqPlayerDataSet (RAM copy vs ROM DMA),
                                  - cutsceneHandlerSetAudioSequence (remaps cutscene
                                    music by reverse-looking-up its ROM address).
                                Don't patch setCurrentAudioSequence: the recomp
                                patches it for its volume sliders (since v1.2.2),
                                and won't load a mod that replaces it.

src/seq_data.c                  gMusicMapChoices[] (per-map cells) + gMusicSeqChoices[]

src/song_match.c                matches the text typed into a setting to a library song.

mod.toml                        the per-map / per-song text boxes; the GUI adds the
                                numbered song list to their descriptions.

native/                         music_loader linked library: reads files (library.txt + .seq) at runtime.
```

Build the `.nrm` (needs `clang` + `ld.lld` for the MIPS patch, the initialized
`hm64-decomp` submodule for the game headers, and `RecompModTool` to package).
Run from the repo root:

```bash
make mod        # compile src/*.c, run RecompModTool, stage music_loader.* into build/
```

Override the tool path if it isn't on `PATH`:
`make mod RECOMPMODTOOL=/path/to/RecompModTool`. The output is
`build/hm64_custom_music.nrm`, with any `native/music_loader.*` copied beside it.

### Standalone executable

PyInstaller does not cross-compile (build the exe on the OS you're going to run on).
The `hm64-decomp` submodule must be initialized:

```bash
git submodule update --init        # provides the converter to bundle
pip install pyinstaller mido
cd hm64_music_tool
pyinstaller hm64_music_tool.spec
```

The result is `hm64_music_tool/dist/hm64-music-tool` (`.exe` on Windows). It
bundles Python, Tkinter, `mido`, and the MIDI→seq converter.

### Native library (music_loader)

Per-platform (`.dll` / `.so` / `.dylib`) but has no dependencies beyond libc.
GitHub Actions builds all three (`.github/workflows/build-native.yml`):

- **Actions tab → "Build music_loader native libraries" → Run workflow** →
  download the three libraries from the run's artifacts.
- **Push a tag `vX.Y.Z`** → the libraries are attached to the GitHub Release.

To build locally, run `make native`. `make mod` runs it automatically before packaging so the DLL's exports always match `mod.toml`.
