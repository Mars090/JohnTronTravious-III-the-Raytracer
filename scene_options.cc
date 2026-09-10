#include "scene_options.h"
#include "colour.h"

// Defaults correspond to the "3 Blue Balls" scene so the renderer can run
// without any command-line arguments.
SceneOptions::SceneOptions()
    : scene_name("3 Blue Balls"),
      output_path("render.ppm"),
      log_path(),
      append_log(false),
      auto_view(false),
      tint_glass(false),
      glass_tint(colour(0.85, 0.95, 1.0)),
      lambertian_bias(1.0),
      metal_bias(1.0),
      dielectric_bias(1.0),
      use_custom_ground(false),
      ground_colour(colour(0.24, 0.55, 0.28)),
      use_custom_accent(false),
      accent_colour(colour(0.75, 0.72, 0.86)),
      use_custom_metal(false),
      metal_colour(colour(0.72, 0.72, 0.72)),
      use_custom_diffuse(false),
      diffuse_colour(colour(0.5, 0.5, 1.0)),
      image_width(-1),       // -1 = unset, resolved later by the scene recipe.
      samples_per_pixel(-1), // -1 = unset, resolved later by the scene recipe.
      max_depth(-1),         // -1 = unset, resolved later by the scene recipe.
      aspect_ratio(-1.0)     // -1 = unset, resolved later by the scene recipe.
{
}
