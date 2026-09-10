# JohnTonTravious III

A physically based ray/path tracing renderer designed to simulate realistic light behavior across diverse scenes while remaining accessible, flexible, and easy to experiment with.

---

## Project Overview

**JohnTonTravious III** implements a C++17 ray/path tracer that simulates light interactions with various materials and surfaces across multiple curated scenes.  
It aims to balance realism, usability, and configurability—allowing users to explore how light behaves in different environments through both GUI and CLI workflows.

---

## Objectives

- **Scene Design:** Create three curated scenes — *Pastel*, *Cornell Box*, and *Random Spheres* — each with unique lighting characteristics.  
- **Dynamic Material Editing:** Allow users to recolour metallic and diffuse materials without modifying code.  
- **Unified GUI:** Provide an intuitive Tkinter-based GUI for scene selection, material adjustments, and render control.  
- **Extensible Controls:** Support CLI overrides, logging, and default presets for advanced customization.  
- **Visual Refinement:** Resolve existing visual artifacts (e.g., the dark stripe in the 3 Blue Balls scene).

---

## Model Description

The renderer traces rays through a chosen scene configuration, sampling surface interactions to compute final pixel colour.  
It supports metals, glass, diffuse surfaces, textured quads, volumetrics, and importance sampling optimizations.

### Features
- Physically based materials (metal, dielectric, diffuse light)
- Volumetric lighting and reflections
- Textured surfaces and procedural noise
- Configurable camera with depth-of-field
- GUI-based configuration and progress monitoring

---

## File Reference Guide

| Filename | Purpose |
| --- | --- |
| `main.cc` | Default entry point using the 3 Blue Balls scene unless overridden. |
| `main_cornell.cc` | Entry point for The Cornell Box of Doom scene. |
| `main_pastel.cc` | Entry point for the 3 Blue Balls scene. |
| `main_random.cc` | Entry point for The Ball Pit playground. |
| `render_scene.cc` | Handles CLI parsing, logging, file management, and render orchestration. |
| `render_scene.h` | Declares the CLI parser and render helpers. |
| `scene_factory.cc` | Builds scenes, wiring materials, lights, and camera defaults. |
| `scene_factory.h` | Exposes scene-building functions. |
| `scene_options.cc` | Initialises configuration options for scenes and rendering. |
| `scene_options.h` | Defines the `SceneOptions` struct and parameters. |
| `camera.h` | Camera math, depth-of-field, and ray emission logic. |
| `colour.h` | Handles colour math, clamping, and PPM output. |
| `rtweekend.h` | Shared constants, RNG helpers, and utilities. |
| `material.h` | Implements materials: Lambertian, Metal, Dielectric, Diffuse Light. |
| `texture.h` | Texture abstractions (solid, checker, noise). |
| `perlin.h` | Perlin noise for procedural texturing. |
| `quad.h` | Defines axis-aligned quads for walls and lights. |
| `sphere.h` | Sphere primitive with hit logic. |
| `hittable.h` | Base interface for ray-intersectable objects. |
| `hittable_list.h` | Groups hittable objects. |
| `bvh.h` | Bounding Volume Hierarchy for fast intersection tests. |
| `aabb.h` | Axis-aligned bounding box math used by BVH. |
| `interval.h` | Interval math utilities for hit ranges. |
| `pdf.h` | Probability density functions for importance sampling. |
| `onb.h` | Orthonormal basis construction for directional sampling. |
| `ray.h` | Core ray class with origin/direction vectors. |
| `vec3.h` | 3D vector operations used throughout. |
| `rtw_stb_image.cc` | stb_image wrapper for texture loading. |
| `rtw_stb_image.h` | Header for stb_image integration. |
| `stb_image.h` | Third-party image loader bundled for standalone builds. |
| `cos_cubed.cc`, `cos_density.cc`, `integrate_x_sq.cc`, `pi.cc`, `sphere_importance.cc`, `sphere_plot.cc`, `estimate_halfway.cc` | Mathematical integration and sampling experiments. |
| `gui.py` | Tkinter GUI with colour pickers, progress feedback, and render management. |
| `cornell.ppm`, `pastel.ppm`, `random.ppm` | Sample output images for the legacy scene names (still valid aliases). |

---

## How to Run

### 1. Build the Renderer
[clang++ -std=c++17 -O3 -pthread main.cc render_scene.cc scene_factory.cc scene_options.cc rtw_stb_image.cc -o render]

### 2. Launch the GUI
[gui.py]

- Choose a scene from the dropdown menu
- Toggle Custom Metal or Custom Diffuse and pick colours
- Adjust image width, sample count, and bounce depth
- Click Render to start
   - Progress appears in the log panel
   - The GUI can automatically open the finished PPM file


## Dependencies
- C++17 compiler with either Clang or GCC
- Python 3.10+ with Tkinter
- CMake (Optional)

NOTE: If the render doesn't actually render in the GUI, rebuild the Render using:
[clang++ -std=c++17 -O3 -pthread main.cc render_scene.cc scene_factory.cc scene_options.cc rtw_stb_image.cc -o render]

...and restart the GUI