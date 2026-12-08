#pragma once

#include <algorithm>
#include "../scene/scene.h"
#include "shader.h"

class Diffuse : public Shader
{
public:
    explicit Diffuse(vec3 diffuseColor)
        : albedo(diffuseColor) {}

    vec3 rayColor(
        const HitStruct& h,
        const std::vector<LightSample>& lights,
        const Scene& scene,
        int depth
    ) override
    {
        vec3 normal = h.normal;
        if (dot(normal, h.viewDir) < 0.0) {
            normal = -normal;
        }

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

        // Adding a random unit vector to the normal favors near-normal bounces.
        vec3 direction = normal + unit_vector(sample);
        if (direction.length_squared() <= 1e-12) {
            direction = normal;
        }

        const ray scatteredRay(h.point, unit_vector(direction));
        return albedo * (directLight + scene.computeRayColor(scatteredRay, depth));
    }

private:
    vec3 albedo;
};
