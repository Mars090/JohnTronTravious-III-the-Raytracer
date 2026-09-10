#ifndef RTW_STB_IMAGE_H
#define RTW_STB_IMAGE_H

#include <iostream>
#include <string>

// Stub image loader: real decoding is disabled, so every load() fails and
// pixel_data() always returns fallback magenta. Keeps texture-dependent code
// running even without an actual image backend wired in.
class rtw_image
{
public:
  rtw_image() = default;

  explicit rtw_image(const char *image_filename)
  {
    if (!load(std::string(image_filename)))
    {
      std::cerr << "WARNING: Image loading is unavailable; using fallback colour for '"
                << image_filename << "'.\n";
    }
  }

  bool load(const std::string &filename)
  {
    (void)filename;
    image_width = 0;
    image_height = 0;
    return false;
  }

  int width() const { return image_width; }

  int height() const { return image_height; }

  const unsigned char *pixel_data(int, int) const
  {
    return fallback_color;
  }

private:
  int image_width = 0;
  int image_height = 0;

  static inline const unsigned char fallback_color[3] = {255, 0, 255};
};

#endif
