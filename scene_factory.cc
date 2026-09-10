#include "scene_factory.h"

#include "material.h"
#include "quad.h"
#include "sphere.h"
#include "scene_options.h"
#include "camera.h"
#include "hittable_list.h"
#include "aabb.h"

#include <algorithm>
#include <cctype>
#include <stdexcept>

namespace
{

    colour resolve_ground_colour(const SceneOptions &options, const colour &fallback)
    {
        return options.use_custom_ground ? options.ground_colour : fallback;
    }

    colour resolve_accent_colour(const SceneOptions &options, const colour &fallback)
    {
        return options.use_custom_accent ? options.accent_colour : fallback;
    }

    colour resolve_diffuse_colour(const SceneOptions &options, const colour &fallback)
    {
        if (options.use_custom_diffuse)
        {
            return options.diffuse_colour;
        }
        return resolve_accent_colour(options, fallback);
    }

    colour resolve_glass_tint(const SceneOptions &options)
    {
        return options.tint_glass ? options.glass_tint : colour(1.0, 1.0, 1.0);
    }

    colour resolve_metal_colour(const SceneOptions &options, const colour &fallback)
    {
        return options.use_custom_metal ? options.metal_colour : fallback;
    }

    void apply_render_overrides(SceneRecipe &recipe, const SceneOptions &options)
    {
        if (options.aspect_ratio > 0.0)
            recipe.cam.aspect_ratio = options.aspect_ratio;
        if (options.image_width > 0)
            recipe.cam.image_width = options.image_width;
        if (options.samples_per_pixel > 0)
            recipe.cam.samples_per_pixel = options.samples_per_pixel;
        if (options.max_depth > 0)
            recipe.cam.max_depth = options.max_depth;
    }

    SceneRecipe make_pastel_scene(const SceneOptions &options)
    {
        SceneRecipe recipe;
        recipe.name = "3 Blue Balls";

        auto ground_colour = resolve_ground_colour(options, colour(0.45, 0.6, 0.35));
        auto ground = make_shared<lambertian>(ground_colour);
        recipe.world.add(make_shared<sphere>(point3(0, -1000, 0), 1000, ground));

        auto wall_colour = resolve_accent_colour(options, colour(0.1, 0.45, 0.55));
        auto wall_mat = make_shared<lambertian>(wall_colour);
        recipe.world.add(make_shared<quad>(point3(-6.0, 0.0, -12.0), vec3(12, 0, 0), vec3(0, 6, 0), wall_mat));

        auto left = make_shared<metal>(resolve_metal_colour(options, colour(0.7, 0.7, 0.7)), 0.02);
        recipe.world.add(make_shared<sphere>(point3(-1.8, 0.55, -2.8), 0.55, left));

        auto main = make_shared<dielectric>(1.5, resolve_glass_tint(options));
        recipe.world.add(make_shared<sphere>(point3(0.0, 1.2, -3.2), 1.2, main));

        auto right = make_shared<lambertian>(resolve_diffuse_colour(options, colour(0.5, 0.5, 1)));
        recipe.world.add(make_shared<sphere>(point3(1.9, 0.7, -2.5), 0.7, right));

        auto light_material = make_shared<diffuse_light>(colour(4.5, 4.5, 4.5));
        auto area_light = make_shared<quad>(point3(-2.5, 5.5, -4.0), vec3(5.0, 0, 0), vec3(0, 0, 5.0), light_material);
        recipe.world.add(area_light);
        recipe.lights.add(area_light);

        recipe.cam.background = colour(0.78, 0.87, 0.96);
        recipe.cam.aspect_ratio = 16.0 / 9.0;
        recipe.cam.image_width = 1600;
        recipe.cam.samples_per_pixel = 400;
        recipe.cam.max_depth = 80;
        recipe.cam.vfov = 35;
        recipe.cam.lookfrom = point3(0.0, 1.6, 4.2);
        recipe.cam.lookat = point3(0.0, 1.0, -3.0);
        recipe.cam.vup = vec3(0, 1, 0);
        recipe.cam.defocus_angle = 0.0;
        recipe.cam.focus_dist = (recipe.cam.lookfrom - recipe.cam.lookat).length();

        apply_render_overrides(recipe, options);
        return recipe;
    }

    SceneRecipe make_cornell_scene(const SceneOptions &options)
    {
        SceneRecipe recipe;
        recipe.name = "The Cornell Box of Doom";

        auto red = make_shared<lambertian>(colour(.65, .05, .05));
        auto white = make_shared<lambertian>(colour(.73, .73, .73));
        auto green = make_shared<lambertian>(colour(.12, .45, .15));
        auto light = make_shared<diffuse_light>(colour(25, 25, 25));

        recipe.world.add(make_shared<quad>(point3(555, 0, 0), vec3(0, 0, 555), vec3(0, 555, 0), green));    // right wall
        recipe.world.add(make_shared<quad>(point3(0, 0, 555), vec3(0, 0, -555), vec3(0, 555, 0), red));     // left wall
        recipe.world.add(make_shared<quad>(point3(0, 555, 0), vec3(555, 0, 0), vec3(0, 0, 555), white));    // ceiling
        recipe.world.add(make_shared<quad>(point3(0, 0, 555), vec3(555, 0, 0), vec3(0, 0, -555), white));   // floor
        recipe.world.add(make_shared<quad>(point3(555, 0, 555), vec3(-555, 0, 0), vec3(0, 555, 0), white)); // back wall

        auto ceiling_light = make_shared<quad>(point3(213, 554, 227), vec3(130, 0, 0), vec3(0, 0, 105), light);
        recipe.world.add(ceiling_light);
        recipe.lights.add(ceiling_light);

        shared_ptr<hittable> box1 = box(point3(0, 0, 0), point3(165, 330, 165), white);
        box1 = make_shared<rotate_y>(box1, 15);
        box1 = make_shared<translate>(box1, vec3(265, 0, 295));
        recipe.world.add(box1);

        auto glass_material = make_shared<dielectric>(1.5, resolve_glass_tint(options));
        recipe.world.add(make_shared<sphere>(point3(190, 90, 190), 90, glass_material));

        recipe.cam.background = colour(0, 0, 0);
        recipe.cam.aspect_ratio = 1.0;
        recipe.cam.image_width = 1200;
        recipe.cam.samples_per_pixel = 800;
        recipe.cam.max_depth = 80;
        recipe.cam.vfov = 40;
        recipe.cam.lookfrom = point3(278, 278, -800);
        recipe.cam.lookat = point3(278, 278, 0);
        recipe.cam.vup = vec3(0, 1, 0);
        recipe.cam.defocus_angle = 0;
        recipe.cam.focus_dist = 10.0;

        apply_render_overrides(recipe, options);
        return recipe;
    }

    SceneRecipe make_random_scene(const SceneOptions &options)
    {
        SceneRecipe recipe;
        recipe.name = "The Ball Pit";

        auto ground = make_shared<lambertian>(resolve_ground_colour(options, colour(0.25, 0.55, 0.22)));
        recipe.world.add(make_shared<sphere>(point3(0, -1000, 0), 1000, ground));

        double lam_bias = std::max(0.0, options.lambertian_bias);
        double metal_bias = std::max(0.0, options.metal_bias);
        double glass_bias = std::max(0.0, options.dielectric_bias);
        double total_bias = lam_bias + metal_bias + glass_bias;
        if (total_bias <= 0.0)
        {
            lam_bias = metal_bias = glass_bias = 1.0;
            total_bias = 3.0;
        }

        for (int a = -30; a <= 30; ++a)
        {
            for (int b = -20; b <= 20; ++b)
            {
                auto radius = 0.15 + 0.15 * random_double();
                point3 center(a + 0.9 * random_double(), radius, b + 0.9 * random_double());

                if ((center - point3(0, radius, 0)).length() <= 0.6)
                    continue;

                double pick = random_double(0, total_bias);
                if (pick < lam_bias)
                {
                    colour albedo = resolve_diffuse_colour(
                        options,
                        colour(random_double(0.2, 0.9), random_double(0.3, 0.9), random_double(0.2, 0.9)));
                    recipe.world.add(make_shared<sphere>(center, radius, make_shared<lambertian>(albedo)));
                }
                else if (pick < lam_bias + metal_bias)
                {
                    colour albedo = resolve_metal_colour(
                        options,
                        colour(random_double(0.5, 0.95), random_double(0.5, 0.95), random_double(0.5, 0.95)));
                    double fuzz = random_double(0.0, 0.3);
                    recipe.world.add(make_shared<sphere>(center, radius, make_shared<metal>(albedo, fuzz)));
                }
                else
                {
                    auto glass_material = make_shared<dielectric>(1.5, resolve_glass_tint(options));
                    recipe.world.add(make_shared<sphere>(center, radius, glass_material));
                }
            }
        }

        recipe.world.add(make_shared<sphere>(point3(-4, 1.2, -1), 1.2,
                                             make_shared<lambertian>(resolve_diffuse_colour(options, colour(0.4, 0.2, 0.1)))));
        recipe.world.add(make_shared<sphere>(point3(0.5, 1.5, -3.5), 1.5,
                                             make_shared<dielectric>(1.5, resolve_glass_tint(options))));
        recipe.world.add(make_shared<sphere>(point3(4, 1.0, 0.5), 1.0,
                                             make_shared<metal>(resolve_metal_colour(options, colour(0.72, 0.68, 0.63)), 0.02)));

        auto light = make_shared<diffuse_light>(colour(9, 8, 7));
        auto sky_light = make_shared<sphere>(point3(-2, 7.5, 1), 2.2, light);
        recipe.world.add(sky_light);
        recipe.lights.add(sky_light);

        recipe.cam.background = colour(0.68, 0.8, 1.0);
        recipe.cam.aspect_ratio = 3.0 / 2.0;
        recipe.cam.image_width = 1600;
        recipe.cam.samples_per_pixel = 20;
        recipe.cam.max_depth = 80;
        recipe.cam.vfov = 25;
        recipe.cam.lookfrom = point3(13, 5, 9);
        recipe.cam.lookat = point3(0, 0.5, 0);
        recipe.cam.vup = vec3(0, 1, 0);
        recipe.cam.defocus_angle = 0.1;
        recipe.cam.focus_dist = 10.0;

        apply_render_overrides(recipe, options);
        return recipe;
    }

} // namespace

SceneRecipe make_scene(const SceneOptions &options)
{
    auto name = options.scene_name;
    std::transform(name.begin(), name.end(), name.begin(), [](unsigned char c)
                   { return static_cast<char>(std::tolower(c)); });

    if (name == "pastel" || name == "3 blue balls")
    {
        return make_pastel_scene(options);
    }

    if (name == "cornell" || name == "the cornell box of doom")
    {
        return make_cornell_scene(options);
    }

    if (name == "random" || name == "the ball pit")
    {
        return make_random_scene(options);
    }

    throw std::runtime_error("Unknown scene recipe: " + options.scene_name);
}
