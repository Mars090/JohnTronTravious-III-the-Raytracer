# JohnTronTravious III

A path tracer written in C++17. It simulates how light bounces between metal, glass, diffuse and emissive surfaces across several scenes, and comes with a Tkinter GUI for choosing a scene, recolouring materials and watching the render progress.

![The Cornell Box of Doom](img/cornell.png)

## Features

- **Materials:** diffuse (Lambertian), metal with adjustable fuzz, glass (dielectric) and area lights
- **Volumes:** constant-density media for smoke and fog
- **Speed:** bounding volume hierarchy (BVH) for fast ray intersection
- **Less noise:** importance sampling with probability density functions towards lights
- **Textures:** image textures, checker patterns and Perlin noise
- **Camera:** adjustable field of view and depth of field
- **GUI:** pick a scene, set image width, samples per pixel and bounce depth, recolour metal and diffuse materials, and follow progress in a log panel

## Scenes

| Scene | Entry point |
|---|---|
| 3 Blue Balls (Pastel) | `main.cc`, `main_pastel.cc` |
| The Cornell Box of Doom | `main_cornell.cc` |
| The Ball Pit (random spheres) | `main_random.cc` |

## Build and run

You need a C++17 compiler (Clang or GCC) and Python 3.10 or later with Tkinter.

```bash
clang++ -std=c++17 -O3 -pthread main.cc render_scene.cc scene_factory.cc scene_options.cc rtw_stb_image.cc -o render
python3 gui.py
```

The renderer writes a PPM image. If the GUI doesn't render, rebuild with the command above and restart it.

## How the code is organised

| Files | Purpose |
|---|---|
| `render_scene.cc`, `render_scene.h` | Command-line options, logging and the render loop |
| `scene_factory.cc`, `scene_options.cc` | Build each scene's objects, materials, lights and camera |
| `camera.h` | Ray generation, depth of field and the per-pixel sampling loop |
| `material.h`, `texture.h`, `perlin.h` | Materials, textures and procedural noise |
| `sphere.h`, `quad.h`, `constant_medium.h` | Geometry and volumes |
| `bvh.h`, `aabb.h`, `interval.h` | Acceleration structure |
| `pdf.h`, `onb.h` | Importance sampling |
| `vec3.h`, `ray.h`, `colour.h` | Core maths and colour output |
| `pi.cc`, `cos_cubed.cc`, `sphere_importance.cc` and others | Small Monte Carlo integration experiments |
| `gui.py` | Tkinter front end |
| `stb_image.h` | Third-party image loader |
