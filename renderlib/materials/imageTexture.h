#pragma once

#include <algorithm>
#include <cstddef>
#include <string>

#include "../core/vec3.h"
#include "png++/png.hpp"

class ImageTexture
{
public:
    explicit ImageTexture(const std::string& filename) : image(filename) {}

    vec3 sample(const vec3& uv) const
    {
        const std::size_t width = image.get_width();
        const std::size_t height = image.get_height();
        const double u = std::clamp(uv.x(), 0.0, 1.0);
        const double v = std::clamp(uv.y(), 0.0, 1.0);
        const auto x = std::min(static_cast<std::size_t>(u * width), width - 1);
        // OBJ UVs start at the bottom, while PNG rows start at the top.
        const auto y = std::min(static_cast<std::size_t>((1.0 - v) * height), height - 1);
        const auto& pixel = image[y][x];
        return vec3(pixel.red, pixel.green, pixel.blue) / 255.0;
    }

private:
    png::image<png::rgb_pixel> image;
};
