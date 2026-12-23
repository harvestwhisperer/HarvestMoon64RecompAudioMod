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
                         each map or built-in song, type which of your songs
                         plays: part of its name, or its number in the list.
                         Leave it empty to keep the original music.
```

### Library and sync

- **Library — unlimited.** Every song you add becomes a named `.seq` file in the
  music folder. You can add as many as songs as you want to your library.
- **Sync** does two things: it writes `music/library.txt` (the load order the mod
  reads at boot) and lists your song names, numbered, beside the mod's settings.
  Run Sync whenever you add or remove songs, then restart the recomp.

## Running the GUI

1. **Browse…** to the `music` folder next to the installed `.nrm` (the tool finds
   the `.nrm` in the folder above it automatically).
2. **Add song from MIDI…** — pick a `.mid`, give it a name.
   **Delete** removes a song.
3. **Sync to game** — writes the `library.txt` file used by the mod and updates the song names shown in the mod menu.
4. Restart the game and map your songs in the mod menu.

## Limits

- **≤ 32 KB per song.** Each song is copied into a 32 KB scratch buffer at play
  time, so longer/denser songs may not fit — the GUI flags any that go over.
- **≤ 23 different songs across maps.** That's how many free slots the game has.
  Maps past that keep their original music. Built-in songs have no such limit.
- **Unmatched names.** If a setting's text doesn't match any song, the original
  music plays.
- **Instruments** come from HM64's own sound bank; the converter's General-MIDI
  mapping (on by default) maps GM patches to the game's instruments.
- **Restart after Sync.** The game reads the song names and library list at
  launch, so changes take effect on the next start.

---

## FAQ

- **"What if my song doesn't sound right?"**
  - There could be a few reasons for this: 
    - 1.) First, the N64 Audio Library (libmus) has a hard upper limit for what pitches a sample can reach. You might experience notes not playing because the pitch is too high based on what pitch the original instrument sample is. You can try transposing the instrument an octave down or changing the instrument entirely
    - 2.) The converter makes a best attempt to convert a given instrument to its closest Harvest Moon 64 equivalement, but this has shortcomings whenever non-standard instruments are used. If you're a composer, your best bet is to edit the midi in a DAW using the Harvest Moon 64 soundfont to your taste. 
- **"What is the GM mapping option?"**
  - Harvest Moon 64 has its own instrument order that differs from the normal instrument order used by midi files. This order is called "general midi." The midi to seq file converter handles this mapping automatically. You'll want to use this unless you've specifically created midi files using the Harvest Moon 64 order (i.e., if composing with an extracted Harvest Moon 64 soundfont)" 
- **How can I preview how it's going to sound? Where can I get a soundfont?**
  - The GUI currently doesn't have any preview functionality. If you're familiar with working with DAWs or MIDI players, you can use the [decomp repo](https://github.com/harvestwhisperer/hm64-decomp) to extract a usable soundfont sf2 file from the ROM and apply that to your MIDI player.
- **I added a custom track, and now the song keeps playing forever on a black screen after certain cutscenes**
  - Some of the cutscenes use songs that don't loop. The code for these cutscenes basically says, "Wait until the song is over then end the cutscene." If you replace one of these tracks with a looping sequence, the cutscene will consequently idle forever. This happens notably in the opening cutscene.
