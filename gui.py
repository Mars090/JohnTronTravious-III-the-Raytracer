import os
import queue
import subprocess
import sys
import threading
import tkinter as tk
from tkinter import colorchooser, filedialog, messagebox, ttk
from typing import Dict, Tuple

RECOMMENDED_SETTINGS: Dict[str, Tuple[int, int, int]] = {
    "3 Blue Balls": (1200, 200, 50),
    "The Cornell Box of Doom": (800, 400, 50),
    "The Ball Pit": (800, 64, 50),
}

BUILD_RENDER_COMMAND = (
    "clang++ -std=c++17 -O2 -I. main.cc render_scene.cc "
    "scene_factory.cc scene_options.cc rtw_stb_image.cc -o render"
)


def color_to_hex(color: Tuple[float, float, float]) -> str:
    r, g, b = [max(0, min(255, int(round(component * 255))))
               for component in color]
    return f"#{r:02x}{g:02x}{b:02x}"


def parse_spinbox_value(text: str, fallback: int) -> int:
    text = text.strip()
    if not text:
        return fallback
    try:
        value = int(text)
    except ValueError:
        return fallback
    return max(1, value)


class RenderGui:
    def __init__(self, root: tk.Tk) -> None:
        self.root = root
        self.root.title("JohnTonTravious III")
        self.root.minsize(860, 640)
        self.root.columnconfigure(0, weight=1)
        self.root.rowconfigure(3, weight=1)

        style = ttk.Style(self.root)
        if sys.platform == "darwin":
            style.configure("TButton", padding=6)
            style.configure("TLabel", padding=4)
        style.configure("Section.TLabelframe", padding=12)
        style.configure("Section.TLabelframe.Label",
                        font=("TkDefaultFont", 11, "bold"))

        os.makedirs("renders", exist_ok=True)

        default_scene = "3 Blue Balls"
        scene_default_path = self._default_output_path(default_scene)
        renderer_default = self._default_renderer_path()

        self.log_queue: "queue.Queue[Tuple[str, object]]" = queue.Queue()
        self.render_thread: threading.Thread | None = None
        self.render_process: subprocess.Popen[str] | None = None
        self.current_default_path = scene_default_path
        self.current_default_settings = RECOMMENDED_SETTINGS[default_scene]

        self.scene_var = tk.StringVar(value=default_scene)
        self.renderer_path_var = tk.StringVar(value=renderer_default)
        self.output_var = tk.StringVar(value=scene_default_path)
        self.auto_open_var = tk.BooleanVar(value=True)
        self.use_metal_var = tk.BooleanVar(value=True)
        self.use_diffuse_var = tk.BooleanVar(value=True)

        metal_default = (0.7, 0.7, 0.7)
        diffuse_default = (0.5, 0.5, 1.0)
        self.metal_color = metal_default
        self.diffuse_color = diffuse_default

        width, samples, depth = self.current_default_settings
        self.image_width_var = tk.StringVar(value=str(width))
        self.samples_var = tk.StringVar(value=str(samples))
        self.max_depth_var = tk.StringVar(value=str(depth))

        self.status_var = tk.StringVar(value="Ready to render.")

        self._build_layout()

        self.scene_var.trace_add("write", self._on_scene_changed)
        self.root.protocol("WM_DELETE_WINDOW", self._on_close)
        self.root.after(100, self._process_log_queue)

    def _default_renderer_path(self) -> str:
        script_dir = os.path.abspath(os.path.dirname(__file__))
        candidate = os.path.join(script_dir, "render")
        if sys.platform == "win32":
            candidate += ".exe"
        return candidate

    def _default_output_path(self, scene: str) -> str:
        safe_scene = scene.lower()
        return os.path.join("renders", f"{safe_scene}_render.ppm")

    def _build_layout(self) -> None:
        container = ttk.Frame(self.root, padding=(16, 16))
        container.grid(row=0, column=0, sticky="nsew")
        container.columnconfigure(0, weight=1)

        header = ttk.Label(
            container,
            text="Use JohnTonTravious III to render some balls!",
            font=("TkDefaultFont", 12),
        )
        header.grid(row=0, column=0, sticky="w", pady=(0, 12))

        controls_frame = ttk.Frame(container)
        controls_frame.grid(row=1, column=0, sticky="ew")
        controls_frame.columnconfigure(0, weight=1)

        self._build_scene_section(controls_frame)
        self._build_color_section(controls_frame)
        self._build_settings_section(controls_frame)
        self._build_output_section(controls_frame)

        self._build_action_section(container)
        self._build_log_section(container)

    def _build_scene_section(self, parent: ttk.Frame) -> None:
        frame = ttk.LabelFrame(parent, text="Scene",
                               style="Section.TLabelframe")
        frame.grid(row=0, column=0, sticky="ew", pady=(0, 12))
        frame.columnconfigure(1, weight=1)

        ttk.Label(frame, text="Recipe").grid(row=0, column=0, sticky="w")
        scene_menu = ttk.OptionMenu(
            frame,
            self.scene_var,
            self.scene_var.get(),
            "3 Blue Balls",
            "The Cornell Box of Doom",
            "The Ball Pit",
        )
        scene_menu.grid(row=0, column=1, sticky="ew", padx=(8, 0))

        description = ttk.Label(
            frame,
            text="Select a scene to render from the available scenes. "
                 "Each scene has its own preset recommended settings.",
            wraplength=480,
        )
        description.grid(row=1, column=0, columnspan=2,
                         sticky="w", pady=(6, 0))

    def _build_color_section(self, parent: ttk.Frame) -> None:
        frame = ttk.LabelFrame(
            parent, text="Material colors", style="Section.TLabelframe")
        frame.grid(row=1, column=0, sticky="ew", pady=(0, 12))
        frame.columnconfigure(2, weight=1)

        ttk.Checkbutton(frame, text="Metal color", variable=self.use_metal_var).grid(
            row=0, column=0, sticky="w")
        self.metal_swatch = tk.Label(frame, text="      ", background=color_to_hex(
            self.metal_color), relief="groove")
        self.metal_swatch.grid(row=0, column=1, padx=(8, 8))
        ttk.Button(frame, text="Pick…", command=lambda: self._choose_color(
            "metal")).grid(row=0, column=2, sticky="w")
        ttk.Label(frame, text="Sets the reflective sphere color. Applies to related metals in each scene.").grid(
            row=1, column=0, columnspan=3, sticky="w", pady=(2, 6)
        )

        ttk.Checkbutton(frame, text="Opaque color", variable=self.use_diffuse_var).grid(
            row=2, column=0, sticky="w")
        self.diffuse_swatch = tk.Label(
            frame, text="      ", background=color_to_hex(self.diffuse_color), relief="groove"
        )
        self.diffuse_swatch.grid(row=2, column=1, padx=(8, 8))
        ttk.Button(frame, text="Pick…", command=lambda: self._choose_color("diffuse")).grid(
            row=2, column=2, sticky="w"
        )
        ttk.Label(frame, text="Controls the matte sphere color. Applies to related opaque materials in each scene.").grid(
            row=3, column=0, columnspan=3, sticky="w", pady=(2, 0)
        )

    def _build_settings_section(self, parent: ttk.Frame) -> None:
        frame = ttk.LabelFrame(
            parent, text="Render Settings", style="Section.TLabelframe")
        frame.grid(row=2, column=0, sticky="ew", pady=(0, 12))

        for column in range(6):
            weight = 0 if column % 2 == 0 else 1
            frame.columnconfigure(column, weight=weight)

        ttk.Label(frame, text="Width (px)").grid(row=0, column=0, sticky="w")
        self.width_spin = ttk.Spinbox(
            frame, from_=64, to=4096, textvariable=self.image_width_var, width=10
        )
        self.width_spin.grid(row=0, column=1, sticky="ew", padx=(6, 18))

        ttk.Label(frame, text="SPP (samples per pixel)").grid(
            row=0, column=2, sticky="w")
        self.samples_spin = ttk.Spinbox(
            frame, from_=1, to=2000, textvariable=self.samples_var, width=10
        )
        self.samples_spin.grid(row=0, column=3, sticky="ew", padx=(6, 18))

        ttk.Label(frame, text="Ray bounces").grid(row=0, column=4, sticky="w")
        self.depth_spin = ttk.Spinbox(
            frame, from_=1, to=200, textvariable=self.max_depth_var, width=10
        )
        self.depth_spin.grid(row=0, column=5, sticky="ew", padx=(6, 0))

        ttk.Label(
            frame,
            text=(
                "Lower SPP for performance, higher for quality. "
                "More ray bounces improve reflections and lighting accuracy."
            ),
        ).grid(row=1, column=0, columnspan=6, sticky="w", pady=(6, 0))

    def _build_output_section(self, parent: ttk.Frame) -> None:
        frame = ttk.LabelFrame(parent, text="Output",
                               style="Section.TLabelframe")
        frame.grid(row=3, column=0, sticky="ew", pady=(0, 12))
        frame.columnconfigure(1, weight=1)

        ttk.Label(frame, text="Renderer").grid(row=0, column=0, sticky="w")
        renderer_entry = ttk.Entry(frame, textvariable=self.renderer_path_var)
        renderer_entry.grid(row=0, column=1, sticky="ew", padx=(6, 6))
        ttk.Button(frame, text="Browse…",
                   command=self._choose_renderer).grid(row=0, column=2)

        ttk.Label(frame, text="Image file").grid(
            row=1, column=0, sticky="w", pady=(8, 0))
        output_entry = ttk.Entry(frame, textvariable=self.output_var)
        output_entry.grid(row=1, column=1, sticky="ew",
                          padx=(6, 6), pady=(8, 0))
        ttk.Button(frame, text="Save to…", command=self._choose_output).grid(
            row=1, column=2, pady=(8, 0))

        ttk.Checkbutton(
            frame, text="Open image when finished", variable=self.auto_open_var
        ).grid(row=2, column=0, columnspan=3, sticky="w", pady=(10, 0))

    def _build_action_section(self, parent: ttk.Frame) -> None:
        frame = ttk.Frame(parent)
        frame.grid(row=2, column=0, sticky="ew", pady=(0, 10))
        frame.columnconfigure(1, weight=1)

        self.render_button = ttk.Button(
            frame, text="Render", command=self.start_render)
        self.render_button.grid(row=0, column=0, sticky="w")

        self.cancel_button = ttk.Button(
            frame, text="Cancel", command=self.cancel_render, state="disabled"
        )
        self.cancel_button.grid(row=0, column=1, sticky="w", padx=(12, 0))

        self.progress = ttk.Progressbar(
            frame, mode="indeterminate", length=160)
        self.progress.grid(row=0, column=2, sticky="e", padx=(12, 0))

        status_label = ttk.Label(parent, textvariable=self.status_var)
        status_label.grid(row=3, column=0, sticky="w")

    def _build_log_section(self, parent: ttk.Frame) -> None:
        frame = ttk.Frame(parent)
        frame.grid(row=4, column=0, sticky="nsew", pady=(12, 0))
        frame.columnconfigure(0, weight=1)
        frame.rowconfigure(0, weight=1)

        self.log_text = tk.Text(
            frame,
            height=12,
            wrap="word",
            state="disabled",
            background="#1e1e1e",
            foreground="#f0f0f0",
        )
        self.log_text.grid(row=0, column=0, sticky="nsew")

        scrollbar = ttk.Scrollbar(
            frame, orient="vertical", command=self.log_text.yview)
        scrollbar.grid(row=0, column=1, sticky="ns")
        self.log_text.configure(yscrollcommand=scrollbar.set)

    def _choose_renderer(self) -> None:
        initial = self.renderer_path_var.get() or self._default_renderer_path()
        path = filedialog.askopenfilename(
            title="Select renderer executable",
            initialfile=os.path.basename(initial),
            initialdir=os.path.dirname(initial) or ".",
        )
        if path:
            self.renderer_path_var.set(path)

    def _choose_output(self) -> None:
        scene = self.scene_var.get()
        default_path = self._default_output_path(scene)
        initial_dir = os.path.dirname(
            self.output_var.get() or default_path) or "."
        path = filedialog.asksaveasfilename(
            title="Save render as",
            defaultextension=".ppm",
            filetypes=[("PPM image", "*.ppm"), ("All files", "*.*")],
            initialdir=initial_dir,
            initialfile=os.path.basename(
                self.output_var.get() or default_path),
        )
        if path:
            self.output_var.set(path)

    def _choose_color(self, selector: str) -> None:
        if selector == "metal":
            current = self.metal_color
        else:
            current = self.diffuse_color

        rgb_255 = tuple(int(component * 255) for component in current)
        color = colorchooser.askcolor(color=rgb_255, title="Pick color")
        if not color or color[0] is None:
            return
        r, g, b = color[0]
        chosen = (r / 255.0, g / 255.0, b / 255.0)

        if selector == "metal":
            self.metal_color = chosen
            self.metal_swatch.configure(background=color_to_hex(chosen))
        else:
            self.diffuse_color = chosen
            self.diffuse_swatch.configure(background=color_to_hex(chosen))

    def _on_scene_changed(self, *_: object) -> None:
        scene = self.scene_var.get()
        new_default = self._default_output_path(scene)

        if self.output_var.get() == self.current_default_path:
            self.output_var.set(new_default)
        self.current_default_path = new_default

        if scene in RECOMMENDED_SETTINGS:
            current_width = parse_spinbox_value(
                self.image_width_var.get(), self.current_default_settings[0])
            current_samples = parse_spinbox_value(
                self.samples_var.get(), self.current_default_settings[1])
            current_depth = parse_spinbox_value(
                self.max_depth_var.get(), self.current_default_settings[2])
            if (
                current_width == self.current_default_settings[0]
                and current_samples == self.current_default_settings[1]
                and current_depth == self.current_default_settings[2]
            ):
                width, samples, depth = RECOMMENDED_SETTINGS[scene]
                self.image_width_var.set(str(width))
                self.samples_var.set(str(samples))
                self.max_depth_var.set(str(depth))
                self.current_default_settings = (width, samples, depth)

    def start_render(self) -> None:
        if self.render_thread and self.render_thread.is_alive():
            messagebox.showinfo(
                "Render in progress", "Please wait for the current render to finish or cancel it.")
            return

        renderer = self.renderer_path_var.get().strip()
        if not renderer:
            messagebox.showerror(
                "Missing renderer", "Provide the path to the compiled renderer executable.")
            return

        def_renderer = self._default_renderer_path()
        if not os.path.isfile(renderer) or not os.access(renderer, os.X_OK):
            if os.path.abspath(renderer) == os.path.abspath(def_renderer):
                messagebox.showerror(
                    "Renderer not built",
                    f"Build the render first with\n{BUILD_RENDER_COMMAND}",
                )
            else:
                messagebox.showerror("Invalid renderer",
                                     f"Cannot execute renderer: {renderer}")
            return

        output_path = self.output_var.get().strip()
        if not output_path:
            messagebox.showerror("Missing output path",
                                 "Choose where to save the rendered image.")
            return

        output_dir = os.path.dirname(output_path)
        if output_dir and not os.path.isdir(output_dir):
            try:
                os.makedirs(output_dir, exist_ok=True)
            except OSError as exc:
                messagebox.showerror(
                    "Output error", f"Unable to create output directory:\n{exc}")
                return

        scene = self.scene_var.get()
        width = parse_spinbox_value(self.image_width_var.get(
        ), RECOMMENDED_SETTINGS.get(scene, (800, 100, 50))[0])
        samples = parse_spinbox_value(self.samples_var.get(
        ), RECOMMENDED_SETTINGS.get(scene, (800, 100, 50))[1])
        depth = parse_spinbox_value(self.max_depth_var.get(
        ), RECOMMENDED_SETTINGS.get(scene, (800, 100, 50))[2])

        cmd = [
            renderer,
            "--scene", scene,
            "--output", output_path,
            "--image-width", str(width),
            "--samples", str(samples),
            "--max-depth", str(depth),
        ]

        if self.use_metal_var.get():
            cmd.extend(["--metal-color", self._format_color(self.metal_color)])
        if self.use_diffuse_var.get():
            cmd.extend(
                ["--diffuse-color", self._format_color(self.diffuse_color)])

        self._clear_log()
        self._append_log(" ".join(self._quote(arg) for arg in cmd))

        self.render_button.configure(state="disabled")
        self.cancel_button.configure(state="normal")
        self.progress.start(12)
        self.status_var.set("Rendering…")

        self.render_thread = threading.Thread(
            target=self._run_render, args=(cmd,), daemon=True)
        self.render_thread.start()

    def cancel_render(self) -> None:
        if not self.render_process:
            return
        try:
            self.render_process.terminate()
            self._append_log("Render cancellation requested.")
            self.status_var.set("Cancelling render…")
        except Exception as exc:
            messagebox.showerror(
                "Cancel failed", f"Unable to cancel render:\n{exc}")

    def _run_render(self, cmd: list[str]) -> None:
        try:
            self.render_process = subprocess.Popen(
                cmd,
                stdout=subprocess.PIPE,
                stderr=subprocess.STDOUT,
                text=True,
                bufsize=1,
                universal_newlines=True,
            )
        except OSError as exc:
            self.log_queue.put(("error", f"Failed to launch renderer: {exc}"))
            self.log_queue.put(("exit", None))
            return

        assert self.render_process.stdout is not None
        with self.render_process.stdout as stream:
            for line in stream:
                self.log_queue.put(("line", line.rstrip()))

        return_code = self.render_process.wait()
        self.log_queue.put(("exit", return_code))
        self.render_process = None

    def _process_log_queue(self) -> None:
        try:
            while True:
                message_type, payload = self.log_queue.get_nowait()
                if message_type == "line":
                    self._append_log(payload)
                elif message_type == "error":
                    self._append_log(str(payload))
                    messagebox.showerror("Renderer error", str(payload))
                elif message_type == "exit":
                    self._on_render_finished(payload)
        except queue.Empty:
            pass
        finally:
            self.root.after(100, self._process_log_queue)

    def _on_render_finished(self, return_code: int | None) -> None:
        self.progress.stop()
        self.render_button.configure(state="normal")
        self.cancel_button.configure(state="disabled")

        if return_code is None:
            self.status_var.set("Renderer did not report an exit code.")
            return

        if return_code == 0:
            self.status_var.set("Render complete.")
            self._append_log("Render finished successfully.")
            if self.auto_open_var.get():
                self._open_output()
        else:
            self.status_var.set(f"Render failed (exit code {return_code}).")
            self._append_log(f"Render exited with code {return_code}.")

    def _open_output(self) -> None:
        output_path = self.output_var.get()
        if not os.path.isfile(output_path):
            self._append_log("Output file not found; skipping auto-open.")
            return

        try:
            if sys.platform == "darwin":
                subprocess.Popen(["open", output_path])
            elif sys.platform == "win32":
                os.startfile(output_path)
            else:
                subprocess.Popen(["xdg-open", output_path])
            self._append_log("Opened rendered image.")
        except Exception as exc:
            self._append_log(f"Unable to open image automatically: {exc}")

    def _append_log(self, message: str) -> None:
        self.log_text.configure(state="normal")
        self.log_text.insert("end", message + "\n")
        self.log_text.see("end")
        self.log_text.configure(state="disabled")

    def _clear_log(self) -> None:
        self.log_text.configure(state="normal")
        self.log_text.delete("1.0", "end")
        self.log_text.configure(state="disabled")

    def _format_color(self, color: Tuple[float, float, float]) -> str:
        return "{:.3f},{:.3f},{:.3f}".format(*color)

    @staticmethod
    def _quote(argument: str) -> str:
        if " " not in argument:
            return argument
        return f'"{argument}"'

    def _on_close(self) -> None:
        if self.render_process:
            if not messagebox.askyesno("Quit", "A render is still in progress. Really exit?"):
                return
            self.cancel_render()
        self.root.destroy()


def main() -> None:
    root = tk.Tk()
    RenderGui(root)
    root.mainloop()


if __name__ == "__main__":
    main()
