# Harvest Moon 64 Custom Music

Play your own music in **Harvest Moon 64: Recompiled**. Convert MIDI files with the
included music tool, then choose which song plays on each map, or in place of each of
the game's built-in songs.

## Installing

1. Click **Manual Download** on this page. Mod managers aren't supported by the recomp.
2. In the recomp, open **Mods**, click **Install Mods** and choose the downloaded zip.
   Don't extract it first.
3. Click **Open Mods Folder** and create a folder named `music` there.
4. Get the music tool, which **Install Mods** doesn't install:
   - **Windows:** extract `hm64-music-tool.exe` from the downloaded zip to anywhere you like.
   - **Linux and macOS (Apple Silicon):** download it from the
     [GitHub releases page](https://github.com/harvestwhisperer/HarvestMoon64RecompAudioMod/releases).

## Adding music

1. Open the music tool, click **Browse…** and choose the `music` folder you created.
2. Click **Add song from MIDI…**, pick a `.mid` file and give the song a name.
   Repeat for each song.
3. Click **Sync to game**. Do this whenever you add or delete songs.
4. Start the recomp and open **Mods > Harvest Moon 64 Custom Music > Configure**.
   For each map or built-in song, type part of one of your songs' names, or its number
   in the list. Leave a setting empty to keep the original music.
5. Restart the recomp to hear your changes.

## Limits

- **32 KB per song.** Longer or denser songs may not play. The tool marks any that are
  too big.
- **23 different songs across maps.** Maps past that keep their original music.
  Replacing built-in songs has no such limit.
- **Unmatched names.** If a setting's text doesn't match any of your songs, the original
  music plays.
- **Instruments** come from the game's own sound bank. The tool's **GM mapping** option
  (on by default) matches standard MIDI instruments to them.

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
