#pragma once

#include <algorithm>
#include <memory>
#include "../scene/scene.h"
#include "imageTexture.h"
#include "shader.h"

class Diffuse : public Shader
{
public:
    explicit Diffuse(vec3 diffuseColor, std::shared_ptr<const ImageTexture> texture = {})
        : albedo(diffuseColor), texture(texture) {}

    vec3 rayColor(
        const HitStruct& h,
        const std::vector<LightSample>& lights,
        const Scene& scene,
        int depth
    ) override
    {
        
        vec3 normal = h.normal;
        // ensure the normal is facing the right direction
        if (dot(normal, h.viewDir) < 0.0) {
            normal = -normal;
        }

        // this uses pi. the simple reaosn for this is that diffuse uses cosine to determine how much light is reflected.
        // the cosine is the dot product of the normal and the light direction. the pi is used to normalize the cosine value to the range 0 to 1.
        // the reason for this is because the reflection of the light is similar to the area of a circle, which is pi * r^2. Since the radius is 1, the area is pi.
        constexpr double pi = 3.14159265358979323846;
        vec3 directLight;
        for (const auto& light : lights) {
            if (light.fromAreaLight) {
                const double cosine = std::max(0.0, dot(normal, light.direction));
                directLight += light.intensity * (cosine / pi);
            }
        }

        vec3 sample;
        double lengthSquared;
        do {
            sample = vec3::random(-1.0, 1.0);
            lengthSquared = sample.length_squared();
        } while (lengthSquared <= 1e-12 || lengthSquared >= 1.0);

        vec3 direction = normal + unit_vector(sample);
        if (direction.length_squared() <= 1e-12) {
            direction = normal;
        }

        const ray scatteredRay(h.point, unit_vector(direction));
        const vec3 surfaceColor = texture ? albedo * texture->sample(h.uv) : albedo;
        return surfaceColor * (directLight + scene.computeRayColor(scatteredRay, depth));
    }

private:
    vec3 albedo;
    std::shared_ptr<const ImageTexture> texture;
};
