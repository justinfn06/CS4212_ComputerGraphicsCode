#pragma once

#include <filesystem>
#include <vector>

#include "glm/glm.hpp"

enum class ShadingModel
{
    Lambertian,
    BlinnPhong
};

struct MaterialData
{
    ShadingModel model = ShadingModel::Lambertian;
    glm::vec3 diffuse{0.7f};
    glm::vec3 specular{0.0f};
    float phongExp = 1.0f;
    std::filesystem::path diffuseMap;
    std::filesystem::path specularMap;
};

struct MeshData
{
    std::vector<float> vertices;
    glm::mat4 modelMatrix{1.0f};
    MaterialData material;
    bool spin = false;
};

struct SceneData
{
    int width = 1000;
    int height = 1000;
    glm::vec3 cameraPosition{0.0f, 0.0f, 10.0f};
    glm::vec3 viewDir{0.0f, 0.0f, -1.0f};
    float focalLength = 1.0f;
    float imagePlaneWidth = 0.5f;
    glm::vec3 lightPosition{0.0f, 0.0f, 2.0f};
    std::vector<MeshData> meshes;
};

SceneData loadScene(const std::filesystem::path& filename);
