# HM64 Custom Music Tool

A small desktop tool that turns your MIDI files into music for the
**Harvest Moon 64: Recompiled Custom Music Mod**.

To get started, there are two parts to getting music into the recomp:

1. **HM64 Music Tool** — builds a library of songs and syncs it into the installed mod.
2. **The mod itself** (`hm64_custom_music.nrm` + the `music_loader` native library) —
   prebuilt and shipped to players. Building it is a developer/CI step (see
   "Building the mod"); players never build anything.

## Instructions

```
1. Install the mod    : drop hm64_custom_music.nrm + the music/ folder into the recomp's mods folder. Depending on your operating system, also place either the music_loader.dll (Windows), music_loader.so (Linux), or music_loader.dylib (Mac) file.

2. Add & sync (GUI)   : Launch the GUI exe and point it to the music/ folder in your mods directory, then
                          - add and convert your MIDIs (MIDI -> named .seq), and
                          - click "Sync to game".

3. Map songs (in game): launch the recomp, open the mod menu (Configure), and for
                         each map or built-in song, select which of your songs
                         plays (by its filename).
```

### Library and sync

- **Library — unlimited.** Every song you add becomes a named `.seq` file in the
  music folder. You can add as many as songs as you want to your library.
- **Sync** does two things: it writes `music/library.txt` (the load order the mod
  reads at boot) and publishes your song filenames into the mod's dropdowns. 
  Run Sync whenever you add or remove songs, then restart the recomp.

## Running the GUI

1. **Browse…** to the `music` folder next to the installed `.nrm` (the tool finds
   the `.nrm` in the folder above it automatically).
2. **Add song from MIDI…** — pick a `.mid`, give it a name.
   **Delete** removes a song.
3. **Sync to game** — writes the `library.txt` file used by the mod and updates the mod's dropdown names.
4. Restart the game and map your songs in the mod menu.

## Limits

- **≤ 32 KB per song.** Each song is copied into a 32 KB scratch buffer at play
  time, so longer/denser songs may not fit — the GUI flags any that go over.
- **Instruments** come from HM64's own sound bank; the converter's General-MIDI
  mapping (on by default) maps GM patches to the game's instruments.
- **Restart after Sync.** The game reads the dropdown names and library list at
  launch, so changes take effect on the next start.

---

## FAQ

- **"What if my song doesn't sound right?"**
  - There could be a few reasons for this: 
    - 1.) First, the N64 Audio Library (libmus) has a hard upper limit for what pitches a sample can reach. You might experience notes not playing because the pitch is too high based on what pitch the original instrument sample is. You can try transposing the instrument an octave down or changing the instrument entirely
    - 2.) The converter makes a best attempt to convert a given instrument to its closest Harvest Moon 64 equivalement, but this has shortcomings whenever non-standard instruments are used. If you're a composer, your best bet is to edit the midi in a DAW using the Harvest Moon 64 soundfont to your taste. 
- **"What is the GM mapping option?"**
  - Harvest Moon 64 has its own instrument order that differs from the normal instrument order used by midi files. This order is called "general midi." The midi to seq file converter handles this mapping automatically. You'll want to use this unless you've specifically created midi files using the Harvest Moon 64 order (i.e., if composing with an extracted Harvest Moon 64 soundfont)" 

## For developers

### Mod structure

```
src/custom_music.c         at boot: reads music/library.txt via the music_loader
                                native library, loads each .seq into a mod-side
                                sequence table (slot i = the i-th file), then
                                applies the mod-menu choices. Patches:
                                  - nuAuStlSeqPlayerDataSet (RAM copy vs ROM DMA),
                                  - setCurrentAudioSequence (mod-side slot table +
                                    built-in-id remap; covers map/title/naming),
                                  - cutsceneHandlerSetAudioSequence (remaps cutscene
                                    music by reverse-looking-up its ROM address).

src/seq_data.c                  gMusicMapChoices[] (per-map cells) + gMusicSeqChoices[]

mod.toml                        the per-map / per-song dropdowns; options ship as
                                just "Default" and the GUI fills in song names.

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
cd tools/hm64_music_tool
pyinstaller hm64_music_tool.spec
```

The result is `tools/hm64_music_tool/dist/hm64-music-tool` (`.exe` on Windows). It
bundles Python, Tkinter, `mido`, and the MIDI→seq converter.

### Native library (music_loader)

Per-platform (`.dll` / `.so` / `.dylib`) but has no dependencies beyond libc.
GitHub Actions builds all three (`.github/workflows/build-native.yml`):

- **Actions tab → "Build music_loader native libraries" → Run workflow** →
  download the three libraries from the run's artifacts.
- **Push a tag `vX.Y.Z`** → the libraries are attached to the GitHub Release.

To build locally, run `make native`. `make mod` runs it automatically before packaging so the DLL's exports always match `mod.toml`.
