#pragma once

#include <memory>

#include "imageTexture.h"
#include "shader.h"

// Returns the base color without applying scene lighting.
class ConstantColor : public Shader
{
public:
    explicit ConstantColor(vec3 value, std::shared_ptr<const ImageTexture> texture = {})
        : value(value), texture(texture) {}

    vec3 rayColor(
        const HitStruct& hit,
        const std::vector<LightSample>&,
        const Scene&,
        int
    ) override
    {
        return texture ? value * texture->sample(hit.uv) : value;
    }

private:
    vec3 value;
    std::shared_ptr<const ImageTexture> texture;
};
