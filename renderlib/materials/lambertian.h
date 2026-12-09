#pragma once
#include <algorithm>
#include <array>
#include <memory>
#include <optional>

#include "imageTexture.h"
#include "shader.h"

class Lambertian : public Shader
{
public:
    explicit Lambertian(vec3 diffuseColor,
                        std::shared_ptr<const ImageTexture> texture = {},
                        double ambient = 0.0,
                        std::optional<std::array<double, 4>> unlitUvBounds = {})
        : kd(diffuseColor), texture(texture), ambient(ambient), unlitUvBounds(unlitUvBounds) {}

    vec3 rayColor(
        const HitStruct& h,
        const std::vector<LightSample>& lights,
        const Scene&,
        int
    ) override
    {
        const vec3 albedo = texture ? kd * texture->sample(h.uv) : kd;
        if (unlitUvBounds) {
            const auto& [minU, minV, maxU, maxV] = *unlitUvBounds;
            if (h.uv.x() >= minU && h.uv.x() <= maxU &&
                h.uv.y() >= minV && h.uv.y() <= maxV) {
                return albedo;
            }
        }

        vec3 result = ambient * albedo;

        for (const auto& light : lights) {
            double nDotL =
                std::max(0.0, dot(h.normal, light.direction));

            result += albedo * light.intensity * nDotL;
        }

        return result;
    }

private:
    vec3 kd;
    std::shared_ptr<const ImageTexture> texture;
    double ambient;
    std::optional<std::array<double, 4>> unlitUvBounds;
};
