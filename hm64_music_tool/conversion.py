"""MIDI -> .seq conversion
"""

import os

from common import HM64MusToolError, REPO_ROOT, SCRATCH_BUFFER_SIZE

MIDI_DIR = os.path.join(REPO_ROOT, "music")


def _get_converter():
    try:
        from converter import SeqConverter
    except Exception as e:  # pragma: no cover - packaging issue
        raise HM64MusToolError(
            f"MIDI->seq converter failed to load: {e}"
        )
    return SeqConverter


def convert_midi(midi_path, out_seq, gm=True, loop=True, quantize=None):
    """Convert a MIDI file to a HM64 .seq. Returns the output path."""

    if not os.path.isabs(midi_path):
        midi_path = os.path.join(MIDI_DIR, midi_path)
    if not os.path.exists(midi_path):
        raise HM64MusToolError(f"MIDI file not found: {midi_path}")
    
    SeqConverter = _get_converter()
    os.makedirs(os.path.dirname(out_seq), exist_ok=True)
    converter = SeqConverter(use_gm_mapping=gm, quantize_grid=quantize)
    converter.convert(midi_path, out_seq, enable_loop=loop)
    
    return out_seq


def convert_library(midi_path, out_name, music_dir, *, gm=True, loop=True,
                    quantize=None):
    """Convert a MIDI into a named .seq into the music folder.
    Returns {name, path, bytes, oversize}.
    """

    if not music_dir:
        raise HM64MusToolError("No music folder chosen.")
    
    name = (out_name or "").strip() or os.path.splitext(os.path.basename(midi_path))[0]

    if not name.lower().endswith(".seq"):
        name += ".seq"
    
    name = os.path.basename(name)        # never escape the folder
    
    os.makedirs(music_dir, exist_ok=True)
    
    out_seq = os.path.join(music_dir, name)
    
    convert_midi(midi_path, out_seq, gm=gm, loop=loop, quantize=quantize)

    size = os.path.getsize(out_seq)
    
    if size % 4:                          # align to 32 bits
        with open(out_seq, "ab") as f:
            f.write(b"\x00" * (4 - size % 4))
        size = os.path.getsize(out_seq)

    return {"name": name, "path": out_seq, "bytes": size,
            "oversize": size > SCRATCH_BUFFER_SIZE}
