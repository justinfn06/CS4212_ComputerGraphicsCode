#include "Sphere.h"

#include <cmath>
#include <stdexcept>

#include "glm/glm.hpp"

static void recordVertex(std::vector<float>& vertices, const glm::vec3& position)
{
    const glm::vec3 normal = glm::normalize(position);

    vertices.insert(vertices.end(), {
        position.x, position.y, position.z,
        normal.x, normal.y, normal.z,
        0.0f, 0.0f
    });
}

static void subdivide(const glm::vec3& v0, const glm::vec3& v1, const glm::vec3& v2, float radius, int depth, std::vector<float>& vertices)
{
    if (depth == 0) {
        recordVertex(vertices, v0);
        recordVertex(vertices, v1);
        recordVertex(vertices, v2);
        return;
    }

    glm::vec3 m0 = (v0 + v1) / 2.0f;
    glm::vec3 m1 = (v1 + v2) / 2.0f;
    glm::vec3 m2 = (v2 + v0) / 2.0f;

    m0 = glm::normalize(m0) * radius;
    m1 = glm::normalize(m1) * radius;
    m2 = glm::normalize(m2) * radius;

    subdivide(v0, m0, m2, radius, depth - 1, vertices);
    subdivide(m0, v1, m1, radius, depth - 1, vertices);
    subdivide(m2, m1, v2, radius, depth - 1, vertices);
    subdivide(m0, m1, m2, radius, depth - 1, vertices);
}

std::vector<float> buildSphereVertices(float radius, int subdivisions)
{
    const float goldenRatio = (1.0f + std::sqrt(5.0f)) / 2.0f;

    glm::vec3 baseVertices[] = {
        {-1.0f,  goldenRatio, 0.0f},
        { 1.0f,  goldenRatio, 0.0f},
        {-1.0f, -goldenRatio, 0.0f},
        { 1.0f, -goldenRatio, 0.0f},
        {0.0f, -1.0f,  goldenRatio},
        {0.0f,  1.0f,  goldenRatio},
        {0.0f, -1.0f, -goldenRatio},
        {0.0f,  1.0f, -goldenRatio},
        { goldenRatio, 0.0f, -1.0f},
        { goldenRatio, 0.0f,  1.0f},
        {-goldenRatio, 0.0f, -1.0f},
        {-goldenRatio, 0.0f,  1.0f}
    };

    const int faces[][3] = {
        {0, 11, 5}, {0, 5, 1},  {0, 1, 7},  {0, 7, 10}, {0, 10, 11},
        {1, 5, 9},  {5, 11, 4}, {11, 10, 2}, {10, 7, 6}, {7, 1, 8},
        {3, 9, 4},  {3, 4, 2},  {3, 2, 6},  {3, 6, 8},  {3, 8, 9},
        {4, 9, 5},  {2, 4, 11}, {6, 2, 10}, {8, 6, 7},  {9, 8, 1}
    };

    for (glm::vec3& vertex : baseVertices) {
        vertex = glm::normalize(vertex) * radius;
    }

    std::vector<float> vertices;

    for (const auto& face : faces) {
        subdivide(baseVertices[face[0]], baseVertices[face[1]], baseVertices[face[2]], radius, subdivisions, vertices);
    }

    return vertices;
}