import json
import os
import sys

THIS_DIR = os.path.dirname(os.path.abspath(__file__))


def _find_project_root():
    """Locate the mod project root (the directory containing mod.toml).
    """

    env = os.environ.get("HM64_MUSIC_TOOL_ROOT")
    
    if env and os.path.exists(os.path.join(env, "mod.toml")):
        return os.path.abspath(env)
    
    starts = []
    if getattr(sys, "frozen", False):
        starts.append(os.path.dirname(sys.executable))

    starts.append(os.getcwd())
    starts.append(THIS_DIR)
    
    for start in starts:
        d = os.path.abspath(start)
        while True:
            if os.path.exists(os.path.join(d, "mod.toml")):
                return d
            parent = os.path.dirname(d)
            if parent == d:
                break
            d = parent
            
    # Fallback
    return os.path.abspath(os.path.join(THIS_DIR, "..", ".."))


REPO_ROOT = _find_project_root()

# Sequence buffer size (nuAuStlPlayerInit)
SCRATCH_BUFFER_SIZE = 0x8000


class HM64MusToolError(Exception):
    """A user-facing problem with the manifest or conversion."""


# --- persisted UI settings -------------------------------------------------
APP_NAME = "HM64MusicTool"
SETTINGS_FILE = "settings.json"


def _config_dir():
    """Per-user writable config directory for this tool."""
    if sys.platform == "win32":
        base = os.environ.get("APPDATA") or os.path.expanduser("~")
    elif sys.platform == "darwin":
        base = os.path.join(os.path.expanduser("~"), "Library", "Application Support")
    else:
        base = os.environ.get("XDG_CONFIG_HOME") or os.path.join(
            os.path.expanduser("~"), ".config")
    return os.path.join(base, APP_NAME)


def settings_path():
    return os.path.join(_config_dir(), SETTINGS_FILE)


def load_settings():
    """Load persisted UI settings; return {} on any problem (best-effort)."""
    try:
        with open(settings_path(), "r", encoding="utf-8") as f:
            data = json.load(f)
        return data if isinstance(data, dict) else {}
    except (OSError, ValueError):
        return {}


def save_settings(settings):
    """Persist UI settings; best-effort, never raises to the caller."""
    try:
        os.makedirs(_config_dir(), exist_ok=True)
        with open(settings_path(), "w", encoding="utf-8") as f:
            json.dump(settings, f, indent=2)
    except OSError:
        pass
