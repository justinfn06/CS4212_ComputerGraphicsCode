#include "scene.h"
#include "../geometry/BoundingVolumeNode.h"

#include <cmath>
#include <limits>

bool Scene::isShadowed(
    const point3& point,
    const point3& lightPosition
) const
{
    constexpr float epsilon = 0.001f;

    ray shadowRay(point, lightPosition - point);

    float tMax = 1.0f;
    HitStruct shadowHit;

    return bvhRoot &&
           bvhRoot->intersect(
               shadowRay, epsilon, tMax, shadowHit
           );
}

void Scene::buildBVH()
{
    if (shapes.empty()) {
        bvhRoot.reset();
        return;
    }

    bvhRoot = std::make_shared<BoundingVolumeNode>(shapes, 0);
}

color Scene::computeRayColor(const ray& r, int depth) const
{
    if (depth <= 0) {
        return color(0, 0, 0);
    }

    constexpr float tMin = 0.001f;
    float tMax = std::numeric_limits<float>::max();

    HitStruct hit;
    const bool hitShape = bvhRoot && bvhRoot->intersect(r, tMin, tMax, hit);

    if (!hitShape) {
        return backgroundColor;
    }

    std::vector<LightSample> visibleLights;

    for (const auto& light : lights) {
        vec3 toLight = light.position - hit.point;

        if (toLight.length_squared() <= 1e-12) {
            continue;
        }

        if (isShadowed(hit.point, light.position)) {
            continue;
        }

        visibleLights.push_back(
            LightSample{unit_vector(toLight), light.intensity}
        );
    }

    const auto lightCount = areaLights.size();
    const bool sampleSubset = areaLightSamples > 0 &&
        static_cast<std::size_t>(areaLightSamples) < lightCount;
    const auto sampleCount = sampleSubset ? static_cast<std::size_t>(areaLightSamples) : lightCount;
    // Scale uniformly selected lights to estimate the contribution of the full set.
    const double sampleWeight = sampleSubset ? static_cast<double>(lightCount) / sampleCount : 1.0;
    for (std::size_t i = 0; i < sampleCount; ++i) {
        const auto index = sampleSubset
            ? std::min(static_cast<std::size_t>(random_double(0.0, lightCount)), lightCount - 1)
            : i;
        const auto& light = areaLights[index];
        const point3 samplePosition = light.samplePosition();
        const vec3 toLight = samplePosition - hit.point;
        const double distanceSquared = toLight.length_squared();
        if (distanceSquared <= 1e-12) {
            continue;
        }

        const vec3 direction = toLight / std::sqrt(distanceSquared);
        const double lightCosine = dot(light.normal, -direction);
        if (lightCosine <= 0.0 || isShadowed(hit.point, samplePosition)) {
            continue;
        }

        const double weight = sampleWeight * light.area * lightCosine / distanceSquared;
        visibleLights.push_back({direction, light.intensity * weight, true});
    }

    return hit.shape->shade(
        hit,
        visibleLights,
        *this,
        depth - 1
    );
}
