#ifndef SCENE_FACTORY_H
#define SCENE_FACTORY_H

#include <string>

#include "camera.h"
#include "hittable_list.h"
#include "scene_options.h"

// A fully defined scene, ready for rendering.
struct SceneRecipe
{
    std::string name;
    camera cam;
    hittable_list world;
    hittable_list lights;
};

// Builds one of the predefined scenes ("3 Blue Balls", "The Cornell Box of
// Doom", "The Ball Pit") according to the given options.
SceneRecipe make_scene(const SceneOptions &options);

#endif
