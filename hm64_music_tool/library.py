"""Music library + .nrm dropdown-label sync for the Harvest Moon 64 Recomp Music Tool.
"""

import os

from common import HM64MusToolError, REPO_ROOT, SCRATCH_BUFFER_SIZE

SEQ_DIST = os.path.join(REPO_ROOT, "build", "music")
LIBRARY_FILE = "library.txt"
LIBRARY_OPTION_PREFIXES = ("map_", "seq_")

def library_list_path(music_dir):
    return os.path.join(music_dir, LIBRARY_FILE)


def library_order(music_dir):
    """Canonical ordered list of library .seq filenames (sorted listing)."""
    return [f["name"] for f in list_library(music_dir)]


def write_library_list(music_dir, names):
    """Write LIBRARY_FILE: one filename per line, in load order."""

    if not music_dir:
        raise HM64MusToolError("No music folder chosen.")
    
    os.makedirs(music_dir, exist_ok=True)

    lines = [
        "# Music library: one .seq filename per line, in load order.",
        "# Active slot i (mod-menu option i+1) loads the i-th file listed here.",
    ]

    lines += [n for n in names if n.strip()]

    with open(library_list_path(music_dir), "w", encoding="utf-8") as f:
        f.write("\n".join(lines) + "\n")


def rewrite_nrm_option_labels(nrm_path, names):
    """Rewrite the .nrm's mod.json so every library dropdown's options are
    "Default" + `names`. Returns the number of dropdowns updated."""

    import zipfile, json, io, shutil, tempfile
    
    if not nrm_path or not os.path.exists(nrm_path):
        raise HM64MusToolError(f".nrm not found: {nrm_path}")
    
    options = ["Default"] + list(names)
    
    with zipfile.ZipFile(nrm_path) as zin:
        items = {info.filename: zin.read(info.filename) for info in zin.infolist()}
    
    if "mod.json" not in items:
        raise HM64MusToolError(f"{nrm_path} has no mod.json (is it a valid .nrm?).")
    
    manifest = json.loads(items["mod.json"].decode("utf-8"))
    schema = manifest.get("config_schema") or {}
    updated = 0
    
    for opt in schema.get("options", []):
        oid = opt.get("id", "")
        if opt.get("type") == "Enum" and oid.startswith(LIBRARY_OPTION_PREFIXES):
            opt["options"] = list(options)
            if opt.get("default") not in options:
                opt["default"] = "Default"
            updated += 1

    items["mod.json"] = json.dumps(manifest, indent=2).encode("utf-8")

    # Rewrite the archive atomically (zips can't edit a single member in place).
    
    fd, tmp = tempfile.mkstemp(suffix=".nrm", dir=os.path.dirname(nrm_path))
    os.close(fd)
    
    try:
        with zipfile.ZipFile(tmp, "w", zipfile.ZIP_DEFLATED) as zout:
            for name, data in items.items():
                zout.writestr(name, data)
        shutil.move(tmp, nrm_path)
    finally:
        if os.path.exists(tmp):
            os.remove(tmp)

    return updated


def find_installed_nrm(music_dir):
    """Locate the installed .nrm. The runtime layout is "<mods>/<mod>.nrm" with
    the music library in "<mods>/music/", so the .nrm sits in the music folder's
    parent. Returns the path or None."""

    if not music_dir:
        return None
    
    parent = os.path.dirname(os.path.normpath(music_dir))
    if not os.path.isdir(parent):
        return None
    
    nrms = sorted(f for f in os.listdir(parent) if f.lower().endswith(".nrm"))
    return os.path.join(parent, nrms[0]) if nrms else None


def apply_library(music_dir, nrm_path=None):
    """Sync the library to disk + the mod: write LIBRARY_FILE, and (if a .nrm is
    given) rewrite its dropdown labels to the real filenames. Run by the GUI
    whenever the library changes. Returns {names, updated}."""

    names = library_order(music_dir)
    write_library_list(music_dir, names)
    updated = rewrite_nrm_option_labels(nrm_path, names) if nrm_path else 0
    return {"names": names, "updated": updated}


def list_library(music_dir):
    """The .seq files in the music folder, sorted, with sizes/oversize flags."""

    out = []

    if music_dir and os.path.isdir(music_dir):
        for fn in sorted(os.listdir(music_dir)):
            if fn.lower().endswith(".seq"):
                size = os.path.getsize(os.path.join(music_dir, fn))
                out.append({"name": fn, "bytes": size,
                            "oversize": size > SCRATCH_BUFFER_SIZE})
                
    return out
