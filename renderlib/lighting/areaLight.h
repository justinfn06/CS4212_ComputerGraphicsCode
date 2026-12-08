#pragma once

#include <stdexcept>
#include "../core/vec3.h"

struct AreaLight
{
    point3 position;
    vec3 intensity;
    vec3 normal;
    double area;

    // area light uses a rectangle for width and height, and normal to define orientation
    AreaLight(point3 position, vec3 intensity, vec3 normal, double width, double length)
        : position(position), intensity(intensity), area(width * length)
    {
        this->normal = unit_vector(normal);
        // calculate width and length vectors based on the normal
        const vec3 reference = std::abs(this->normal.x()) < 0.9 ? vec3(1, 0, 0) : vec3(0, 1, 0);
        const vec3 widthDirection = unit_vector(cross(reference, this->normal));
        widthVector = width * widthDirection;
        lengthVector = length * cross(this->normal, widthDirection);
    }

    // sample a random spot on the area lights surface
    point3 samplePosition() const
    {
        return position + random_double(-0.5, 0.5) * widthVector + random_double(-0.5, 0.5) * lengthVector;
    }

private:
    vec3 widthVector;
    vec3 lengthVector;
};
