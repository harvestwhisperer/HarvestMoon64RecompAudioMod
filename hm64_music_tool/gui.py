"""GUI for adding custom music to Harvest Moon 64 Recompiled.

Packages into a standalone executable with PyInstaller
"""

import os
import sys
import threading
import traceback

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import common  
import conversion  
import library  

try:
    import tkinter as tk
    from tkinter import ttk, filedialog, messagebox, simpledialog
except ImportError:  # pragma: no cover - environment without Tcl/Tk
    sys.stderr.write(
        "Tkinter is not available. Install it (Debian/Ubuntu: "
        "`sudo apt install python3-tk`) or run a Python build that includes Tk.\n"
    )
    raise


class App(tk.Tk):
    def __init__(self):
        super().__init__()
        self.title("Harvest Moon 64 - Custom Music")
        self.geometry("820x600")
        self.minsize(720, 540)

        self.settings = common.load_settings()

        saved = self.settings.get("music_dir", "")
        if saved and os.path.isdir(saved):
            self.music_dir = saved
        elif os.path.isdir(library.SEQ_DIST):
            self.music_dir = library.SEQ_DIST
        else:
            self.music_dir = ""

        self.midi_dir = self.settings.get("midi_dir", "")
        self.nrm_path = None

        self._build_ui()
        self._reload()
        self.after(150, self._first_run_hint)

    # --- layout ---------------------------------------------------------

    def _build_ui(self):

        root = ttk.Frame(self, padding=10)
        root.pack(fill="both", expand=True)

        # Music folder picker
        top = ttk.LabelFrame(root, text="Mod music folder", padding=8)
        top.pack(fill="x")

        ttk.Label(
            top,
            text="The “music” folder in the recomp mod directory",
            wraplength=780, foreground="#555",
        ).pack(anchor="w", pady=(0, 6))

        row = ttk.Frame(top)
        row.pack(fill="x")
        
        self.dir_var = tk.StringVar(value=self.music_dir)

        ttk.Entry(row, textvariable=self.dir_var).pack(side="left", fill="x", expand=True)
        ttk.Button(row, text="Browse…", command=self.on_browse_dir).pack(side="left", padx=(6, 0))

        # Library pane
        lib = ttk.LabelFrame(root, text="Song Library", padding=8)
        lib.pack(fill="both", expand=True, pady=(10, 0))

        self.lib = ttk.Treeview(lib, columns=("size",), show="tree headings", height=6)
        self.lib.heading("#0", text="File")
        self.lib.heading("size", text="Size")
        self.lib.column("#0", width=320)
        self.lib.column("size", width=120, anchor="center")
        self.lib.pack(fill="both", expand=True)

        btns = ttk.Frame(lib)
        btns.pack(fill="x", pady=(8, 0))
        
        ttk.Button(btns, text="Add song from MIDI…", command=self.on_add_song).pack(side="left")
        ttk.Button(btns, text="Delete", command=self.on_delete_song).pack(side="left", padx=(6, 0))
        
        self.gm = tk.BooleanVar(value=self.settings.get("gm", True))
        self.loop = tk.BooleanVar(value=self.settings.get("loop", True))

        ttk.Checkbutton(btns, text="GM mapping", variable=self.gm,
                        command=self._save_toggles).pack(side="right")
        ttk.Checkbutton(btns, text="Loop", variable=self.loop,
                        command=self._save_toggles).pack(side="right", padx=(0, 10))

        # Sync
        sync = ttk.Frame(root)
        sync.pack(fill="x", pady=(10, 0))
        
        ttk.Button(sync, text="⟳ Sync to game", command=self.on_sync).pack(side="left")
        ttk.Label(
            sync,
            text="Writes the library list and shows your song names in the mod's "
                 "settings. Run after adding or removing songs.",
            wraplength=600, foreground="#555",
        ).pack(side="left", padx=(10, 0))

        # Log + status
        logframe = ttk.LabelFrame(root, text="Output", padding=6)
        logframe.pack(fill="x", pady=(10, 0))

        self.log = tk.Text(logframe, height=6, wrap="word", state="disabled",
                           font=("Consolas", 9) if os.name == "nt" else ("Monospace", 9))
        self.log.pack(side="left", fill="both", expand=True)
        
        sb = ttk.Scrollbar(logframe, command=self.log.yview)
        sb.pack(side="right", fill="y")
        
        self.log.configure(yscrollcommand=sb.set)

        self.status = ttk.Label(root, anchor="w", relief="sunken", padding=4)
        self.status.pack(fill="x", pady=(6, 0))

    # --- helpers --------------------------------------------------------

    def _log(self, msg, clear=True):
        self.log.configure(state="normal")
        if clear:
            self.log.delete("1.0", "end")
        self.log.insert("end", msg if isinstance(msg, str) else repr(msg))
        self.log.see("end")
        self.log.configure(state="disabled")

    def _first_run_hint(self):
        if not self.music_dir:
            self._log("Click “Browse…” and choose the “music” folder next to your "
                      "installed mod (.nrm).")

    def _selected_lib(self):
        sel = self.lib.selection()
        return self.lib.item(sel[0], "text") if sel else None

    def _save_toggles(self):
        self.settings["gm"] = self.gm.get()
        self.settings["loop"] = self.loop.get()
        common.save_settings(self.settings)

    def _reload(self):
        self.music_dir = self.dir_var.get().strip()
        self.nrm_path = library.find_installed_nrm(self.music_dir) if self.music_dir else None
        if self.settings.get("music_dir") != self.music_dir:
            self.settings["music_dir"] = self.music_dir
            common.save_settings(self.settings)
        self.lib.delete(*self.lib.get_children())
        
        for item in library.list_library(self.music_dir):
            size = f"{item['bytes']} B" + ("  >32KB!" if item["oversize"] else "")
            self.lib.insert("", "end", iid=item["name"], text=item["name"], values=(size,))
        
        where = self.music_dir or "(no folder selected)"
        nrm = os.path.basename(self.nrm_path) if self.nrm_path else "not found"
        
        self.status.configure(
            text=f"Mod (.nrm): {nrm}   |   "
                 f"Songs: {len(self.lib.get_children())}   |   "
                 f"Music folder: {where}")

    # --- actions --------------------------------------------------------

    def on_browse_dir(self):
        d = filedialog.askdirectory(
            title="Choose the mod's music folder",
            initialdir=self.music_dir or "")
        if not d:
            return
        self.dir_var.set(d)
        self._reload()
        msg = f"Using music folder: {d}"
        if not self.nrm_path:
            msg += ("\n\nThe custom music mod (.nrm) wasn't found in the parent folder. You can still add "
                    "songs; put this music folder next to the installed .nrm so "
                    "Sync can bake in the song names.")
        self._log(msg)

    def on_add_song(self):
        if not self.dir_var.get().strip():
            messagebox.showwarning("No folder", "Choose the mod's music folder first.")
            return
        path = filedialog.askopenfilename(
            title="Choose a MIDI file",
            initialdir=self.midi_dir or "",
            filetypes=[("MIDI files", "*.mid *.midi"), ("All files", "*.*")])
        if not path:
            return
        self.midi_dir = os.path.dirname(path)
        self.settings["midi_dir"] = self.midi_dir
        common.save_settings(self.settings)
        default = os.path.splitext(os.path.basename(path))[0]
        name = simpledialog.askstring(
            "Song name", "Name for this song (used as the .seq filename):",
            initialvalue=default, parent=self)
        if name is None:
            return
        self._log(f"Converting {os.path.basename(path)}…")
        threading.Thread(target=self._convert_worker, args=(path, name), daemon=True).start()

    def _convert_worker(self, midi_path, name):
        try:
            r = conversion.convert_library(
                midi_path, name, self.dir_var.get().strip(),
                gm=self.gm.get(), loop=self.loop.get())
            self.after(0, self._convert_done, r, None)
        except common.HM64MusToolError as e:
            self.after(0, self._convert_done, None, str(e))
        except Exception:  # noqa: BLE001
            self.after(0, self._convert_done, None, traceback.format_exc())

    def _convert_done(self, result, error):
        if error:
            self._log("FAILED\n\n" + error)
            return
        self._reload()
        if self.lib.exists(result["name"]):
            self.lib.selection_set(result["name"])
        msg = f"Added “{result['name']}” ({result['bytes']} bytes)."
        if result["oversize"]:
            msg += ("\n\nWARNING: over the 32 KB limit — it may not play. "
                    "Try a shorter/simpler MIDI.")
        msg += "\n\nAdd more, then click “Sync to game”."
        self._log(msg)

    def on_delete_song(self):
        name = self._selected_lib()
        if not name or not self.music_dir:
            return
        if not messagebox.askyesno("Delete song", f"Delete “{name}” from the library?"):
            return
        try:
            os.remove(os.path.join(self.music_dir, name))
        except OSError as e:
            messagebox.showerror("Could not delete", str(e))
            return
        self._reload()
        self._log(f"Deleted “{name}”. Click “Sync to game” to update the mod.")

    def on_sync(self):
        if not self.music_dir:
            messagebox.showwarning("No folder", "Choose the mod's music folder first.")
            return
        try:
            result = library.apply_library(self.music_dir, self.nrm_path)
        except common.HM64MusToolError as e:
            messagebox.showerror("Sync failed", str(e))
            return
        except Exception:  # noqa: BLE001
            self._log("FAILED\n\n" + traceback.format_exc())
            return
        names = result["names"]
        if not self.nrm_path:
            self._log(
                f"Wrote the library list ({len(names)} song(s)) to music/"
                f"{library.LIBRARY_FILE}.\n\nThe custom music mod (.nrm) wasn't found next to the music "
                "folder, so the song names were NOT updated. Move this music "
                "folder next to the installed .nrm and Sync again.")
            return
        self._log(
            f"Synced {len(names)} song(s).\n"
            f"• Wrote music/{library.LIBRARY_FILE} (load order).\n"
            f"• Updated {result['updated']} setting(s) in "
            f"{os.path.basename(self.nrm_path)} with your song names.\n\n"
            "Restart recomp and open the mod menu.")


def main():
    App().mainloop()


if __name__ == "__main__":
    main()
