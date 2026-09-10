#ifndef SCENE_OPTIONS_H
#define SCENE_OPTIONS_H

#include <string>
#include "colour.h"

// Configurable parameters for a rendering session, populated from CLI
// arguments and consumed by scene_factory.cc and render_scene.cc.
struct SceneOptions
{
    SceneOptions();

    std::string scene_name;
    std::string output_path;
    std::string log_path;

    bool append_log;
    bool auto_view;

    bool tint_glass;
    colour glass_tint;

    // Relative sampling weights used by the random scene generator.
    double lambertian_bias;
    double metal_bias;
    double dielectric_bias;

    bool use_custom_ground;
    colour ground_colour;

    bool use_custom_accent;
    colour accent_colour;

    bool use_custom_metal;
    colour metal_colour;

    bool use_custom_diffuse;
    colour diffuse_colour;

    int image_width;
    int samples_per_pixel;
    int max_depth;
    double aspect_ratio;
};

#endif
