#include "render_scene.h"

#include <exception>
#include <iostream>

int main(int argc, char **argv)
{
    try
    {
        SceneOptions options = parse_scene_cli(argc, argv, "3 Blue Balls");
        SceneRecipe recipe = make_scene(options);
        render_scene(recipe, options);
    }
    catch (const std::exception &ex)
    {
        std::cerr << "Error: " << ex.what() << '\n';
        return 1;
    }

    return 0;
}
