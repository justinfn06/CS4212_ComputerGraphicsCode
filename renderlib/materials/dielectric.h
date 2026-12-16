#pragma once

#include <cmath>
#include "../scene/scene.h"
#include "shader.h"

class Dielectric : public Shader
{
public:
    explicit Dielectric(double refractiveIndex)
        : refractiveIndex(refractiveIndex) {}

    vec3 rayColor(
        const HitStruct& h,
        const std::vector<LightSample>&,
        const Scene& scene,
        int depth
    ) override
    {
        const vec3 incoming = -h.viewDir;
        const bool entering = dot(incoming, h.normal) < 0.0;
        const vec3 normal = entering ? h.normal : -h.normal;
        const double ratio = entering ? 1.0 / refractiveIndex : refractiveIndex;

        const double cosTheta = std::fmin(dot(-incoming, normal), 1.0);
        const double sinTheta = std::sqrt(std::fmax(0.0, 1.0 - cosTheta * cosTheta));

        const bool cannotRefract = ratio * sinTheta > 1.0;
        vec3 direction;

        if (cannotRefract || reflectance(cosTheta, ratio) > random_double()) {
            direction = reflect(incoming, normal);
        } else {
            direction = refract(incoming, normal, ratio);
        }

        const ray scatteredRay(h.point, direction);
        return scene.computeRayColor(scatteredRay, depth);
    }

private:
    double refractiveIndex;

    static double reflectance(double cosine, double ratio)
    {
        double r0 = (1.0 - ratio) / (1.0 + ratio);
        r0 *= r0;
        return r0 + (1.0 - r0) * std::pow(1.0 - cosine, 5.0);
    }
};