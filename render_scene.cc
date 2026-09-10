#include "render_scene.h"

#include "colour.h"
#include "scene_factory.h"
#include "scene_options.h"
#include "camera.h"
#include "hittable_list.h"

#include <cstdlib>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

namespace
{

    // Temporarily redirects an output stream (e.g. std::cout) to a different
    // buffer, restoring the original on destruction.
    class StreamRedirect
    {
    public:
        StreamRedirect(std::ostream &stream, std::streambuf *new_buffer)
            : stream(stream), previous_buffer(stream.rdbuf(new_buffer)) {}

        ~StreamRedirect()
        {
            stream.rdbuf(previous_buffer);
        }

        StreamRedirect(const StreamRedirect &) = delete;
        StreamRedirect &operator=(const StreamRedirect &) = delete;

    private:
        std::ostream &stream;
        std::streambuf *previous_buffer;
    };

    [[noreturn]] void print_usage_and_exit(const std::string &default_scene)
    {
        std::cout << "Usage: renderer [options]\n\n"
                  << "Options:\n"
                  << "  --scene NAME            Scene recipe (3 Blue Balls, The Cornell Box of Doom, The Ball Pit). "
                     "Default for this entry point: "
                  << default_scene << "\n"
                  << "  --output PATH           Destination PPM file. Default render.ppm\n"
                  << "  --log PATH              Optional log file (use --append-log to append)\n"
                  << "  --append-log            Append instead of truncating the log file\n"
                  << "  --image-width N         Override image width in pixels\n"
                  << "  --samples N             Override samples per pixel\n"
                  << "  --max-depth N           Override maximum bounce depth\n"
                  << "  --aspect R              Override aspect ratio\n"
                  << "  --ground-color R,G,B    Override ground/albedo color\n"
                  << "  --accent-color R,G,B    Override accent color used by recipes\n"
                  << "  --metal-color R,G,B     Override metal sphere color\n"
                  << "  --diffuse-color R,G,B   Override diffuse sphere color\n"
                  << "  --tint-glass            Enable tinted glass with default tint\n"
                  << "  --tint-color R,G,B      Set glass tint and enable tinting\n"
                  << "  --bias-lambertian W     Bias for lambertian spheres in random scene\n"
                  << "  --bias-metal W          Bias for metal spheres\n"
                  << "  --bias-glass W          Bias for glass spheres\n"
                  << "  --open                  Automatically open the rendered image\n"
                  << "  --help, -h              Show this help message\n";
        std::exit(0);
    }

    int parse_int(const std::string &value, const std::string &option)
    {
        char *end = nullptr;
        long parsed = std::strtol(value.c_str(), &end, 10);
        if (!end || *end != '\0')
            throw std::runtime_error("Invalid integer for " + option + ": " + value);
        return static_cast<int>(parsed);
    }

    double parse_double(const std::string &value, const std::string &option)
    {
        char *end = nullptr;
        double parsed = std::strtod(value.c_str(), &end);
        if (!end || *end != '\0')
            throw std::runtime_error("Invalid numeric value for " + option + ": " + value);
        return parsed;
    }

    // Parses a colour of the form "R,G,B".
    colour parse_colour(const std::string &value, const std::string &option)
    {
        std::stringstream ss(value);
        double rgb[3];
        char comma = 0;
        for (int i = 0; i < 3; ++i)
        {
            if (!(ss >> rgb[i]))
                throw std::runtime_error("Invalid colour component for " + option + ": " + value);
            if (i < 2 && (!(ss >> comma) || comma != ','))
                throw std::runtime_error("Colours must be comma-separated for " + option + ": " + value);
        }
        return colour(rgb[0], rgb[1], rgb[2]);
    }

} // namespace

SceneOptions parse_scene_cli(int argc, char **argv, const std::string &default_scene)
{
    SceneOptions options;
    options.scene_name = default_scene;

    for (int i = 1; i < argc; ++i)
    {
        std::string arg = argv[i];

        auto require_value = [&](const std::string &option) -> std::string
        {
            if (i + 1 >= argc)
                throw std::runtime_error("Missing value for option " + option);
            return argv[++i];
        };

        if (arg == "--scene")
        {
            options.scene_name = require_value(arg);
        }
        else if (arg == "--output")
        {
            options.output_path = require_value(arg);
        }
        else if (arg == "--log")
        {
            options.log_path = require_value(arg);
        }
        else if (arg == "--append-log")
        {
            options.append_log = true;
        }
        else if (arg == "--image-width")
        {
            options.image_width = parse_int(require_value(arg), arg);
        }
        else if (arg == "--samples")
        {
            options.samples_per_pixel = parse_int(require_value(arg), arg);
        }
        else if (arg == "--max-depth")
        {
            options.max_depth = parse_int(require_value(arg), arg);
        }
        else if (arg == "--aspect")
        {
            options.aspect_ratio = parse_double(require_value(arg), arg);
        }
        else if (arg == "--ground-color" || arg == "--ground-colour")
        {
            options.ground_colour = parse_colour(require_value(arg), arg);
            options.use_custom_ground = true;
        }
        else if (arg == "--accent-color" || arg == "--accent-colour")
        {
            options.accent_colour = parse_colour(require_value(arg), arg);
            options.use_custom_accent = true;
        }
        else if (arg == "--metal-color" || arg == "--metal-colour")
        {
            options.metal_colour = parse_colour(require_value(arg), arg);
            options.use_custom_metal = true;
        }
        else if (arg == "--diffuse-color" || arg == "--diffuse-colour")
        {
            options.diffuse_colour = parse_colour(require_value(arg), arg);
            options.use_custom_diffuse = true;
        }
        else if (arg == "--tint-glass")
        {
            options.tint_glass = true;
        }
        else if (arg == "--tint-color" || arg == "--tint-colour")
        {
            options.glass_tint = parse_colour(require_value(arg), arg);
            options.tint_glass = true;
        }
        else if (arg == "--bias-lambertian")
        {
            options.lambertian_bias = parse_double(require_value(arg), arg);
        }
        else if (arg == "--bias-metal")
        {
            options.metal_bias = parse_double(require_value(arg), arg);
        }
        else if (arg == "--bias-glass")
        {
            options.dielectric_bias = parse_double(require_value(arg), arg);
        }
        else if (arg == "--open")
        {
            options.auto_view = true;
        }
        else if (arg == "-h" || arg == "--help")
        {
            print_usage_and_exit(default_scene);
        }
        else
        {
            throw std::runtime_error("Unknown argument: " + arg);
        }
    }

    return options;
}

void render_scene(const SceneRecipe &recipe, const SceneOptions &options)
{
    std::ofstream image_stream(options.output_path.c_str(), std::ios::out | std::ios::trunc);
    if (!image_stream)
        throw std::runtime_error("Unable to open output file: " + options.output_path);

    std::ofstream log_stream;
    if (!options.log_path.empty())
    {
        auto mode = std::ios::out;
        if (options.append_log)
            mode |= std::ios::app;
        log_stream.open(options.log_path.c_str(), mode);
        if (!log_stream)
            throw std::runtime_error("Unable to open log file: " + options.log_path);
    }

    auto log_line = [&](const std::string &message)
    {
        std::clog << message << '\n';
        if (log_stream.is_open())
        {
            log_stream << message << '\n';
            log_stream.flush();
        }
    };

    // Redirect std::cout so the camera's PPM output goes to the image file.
    StreamRedirect redirect_cout(std::cout, image_stream.rdbuf());

    const double aspect = recipe.cam.aspect_ratio > 0.0 ? recipe.cam.aspect_ratio : 1.0;
    int image_height = static_cast<int>(recipe.cam.image_width / aspect);
    if (image_height < 1)
        image_height = 1;

    log_line("Scene: " + recipe.name);
    log_line("Output file: " + options.output_path);
    log_line(
        "Image: " + std::to_string(recipe.cam.image_width) + "x" + std::to_string(image_height) +
        " | spp=" + std::to_string(recipe.cam.samples_per_pixel) +
        " | max_depth=" + std::to_string(recipe.cam.max_depth));

    camera cam = recipe.cam;
    cam.render(recipe.world, recipe.lights);

    log_line("Render complete.");

    if (options.auto_view)
    {
#ifdef _WIN32
        std::string command = "start \"\" \"" + options.output_path + "\"";
#elif __APPLE__
        std::string command = "open \"" + options.output_path + "\"";
#else
        std::string command = "xdg-open \"" + options.output_path + "\"";
#endif
        log_line("Launching viewer: " + command);
        int result = std::system(command.c_str());
        if (result != 0)
            log_line("Viewer command exited with code " + std::to_string(result));
    }
}
