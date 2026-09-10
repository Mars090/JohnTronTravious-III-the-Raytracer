#ifndef RENDER_SCENE_H
#define RENDER_SCENE_H

#include <string>

#include "scene_factory.h"
#include "scene_options.h"

// Parses command-line arguments into a SceneOptions, using default_scene when
// --scene is not given.
SceneOptions parse_scene_cli(int argc, char **argv, const std::string &default_scene);

// Renders the given SceneRecipe with the provided options: writes the output
// file, logs progress, and optionally auto-opens the image.
void render_scene(const SceneRecipe &recipe, const SceneOptions &options);

#endif
