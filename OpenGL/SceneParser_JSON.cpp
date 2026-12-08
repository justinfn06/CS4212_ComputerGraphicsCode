#include "SceneParser_JSON.h"

#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>

#include <nlohmann/json.hpp>

#include "glm/gtc/matrix_transform.hpp"
#include "model_obj.h"
#include "Sphere.h"

using nlohmann::json;

static glm::vec3 parseVec3(const json& value)
{
    if (value.is_array() && value.size() == 3) {
        return glm::vec3(
            value[0].get<float>(),
            value[1].get<float>(),
            value[2].get<float>()
        );
    }

    if (value.is_string()) {
        std::stringstream stream(value.get<std::string>());
        glm::vec3 vector(0.0f);
        if (stream >> vector.x >> vector.y >> vector.z) {
            return vector;
        }
    }

    throw std::runtime_error("Expected a three-component vector.");
}

static glm::mat4 parseTransformData(const json& transformData)
{
    const glm::mat4 identity(1.0f);
    glm::mat4 modelMatrix(1.0f);

    for (const auto& info : transformData) {
        const std::string type = info.at("type").get<std::string>();
        glm::mat4 transform(1.0f);

        if (type == "translate") {
            transform = glm::translate(identity, parseVec3(info.at("amount")));
        }
        else if (type == "scale") {
            glm::vec3 scale = parseVec3(info.at("amount"));
            if (scale.x == 0.0f || scale.y == 0.0f || scale.z == 0.0f) {
                throw std::runtime_error("Scale components must be nonzero.");
            }
            transform = glm::scale(identity, scale);
        }
        else if (type == "rotation") {
            const std::string axisName = info.at("axis").get<std::string>();
            glm::vec3 axis(0.0f);

            if (axisName == "X") {
                axis.x = 1.0f;
            }
            else if (axisName == "Y") {
                axis.y = 1.0f;
            }
            else if (axisName == "Z") {
                axis.z = 1.0f;
            }
            else {
                throw std::runtime_error("Unknown rotation axis: " + axisName);
            }

            float angle = glm::radians(info.at("amount").get<float>());
            transform = glm::rotate(identity, angle, axis);
        }
        else {
            throw std::runtime_error("Unknown transform: " + type);
        }

        modelMatrix = modelMatrix * transform;
    }

    return modelMatrix;
}

static void addVertex(std::vector<float>& vertices,
                      const glm::vec3& position,
                      const glm::vec3& normal,
                      const glm::vec2& uv = glm::vec2(0.0f))
{
    vertices.insert(vertices.end(), {
        position.x, position.y, position.z,
        normal.x, normal.y, normal.z,
        uv.x, uv.y
    });
}

static void loadOBJ(const std::filesystem::path& filename,
                    std::vector<float>& vertices)
{
    ModelOBJ model;
    if (!model.import(filename.string().c_str()) ||
        model.getNumberOfIndices() == 0) {
        throw std::runtime_error("error " + filename.string());
    }
    const int* indices = model.getIndexBuffer();
    vertices.reserve(static_cast<std::size_t>(model.getNumberOfIndices()) * 8);

    for (int i = 0; i < model.getNumberOfIndices(); ++i) {
        const ModelOBJ::Vertex& vertex = model.getVertex(indices[i]);

        addVertex(
            vertices,
            glm::vec3(vertex.position[0], vertex.position[1], vertex.position[2]),
            glm::vec3(vertex.normal[0], vertex.normal[1], vertex.normal[2]),
            glm::vec2(vertex.texCoord[0], vertex.texCoord[1])
        );
    }
}

SceneData loadScene(const std::filesystem::path& filename)
{
    std::ifstream input(filename);
    json data;
    input >> data;
    const json& context = data.contains("scene") ? data.at("scene") : data;

    SceneData scene;

    if (context.contains("image")) {
        const json& image = context.at("image");
        scene.width = image.value("width", scene.width);
        scene.height = image.value("height", scene.height);
    }

    const json& camera = context.at("camera").at(0);
    scene.cameraPosition = parseVec3(camera.at("position"));
    if (camera.contains("lookatPoint")) {
        scene.viewDir = parseVec3(camera.at("lookatPoint")) - scene.cameraPosition;
    }
    else {
        scene.viewDir = parseVec3(camera.at("viewDir"));
    }
    scene.focalLength = camera.value("focalLength", 1.0f);
    scene.imagePlaneWidth = camera.value("imagePlaneWidth", 0.5f);

    scene.lightPosition = parseVec3(context.at("light").at(0).at("position"));

    std::unordered_map<std::string, MaterialData> materials;
    if (context.contains("shader")) {
        for (const auto& shader : context.at("shader")) {
            const std::string name =
                shader.value("name", shader.value("_name", ""));
            const std::string type =
                shader.value("type", shader.value("_type", "Lambertian"));

            MaterialData material;
            if (type == "BlinnPhong") {
                material.model = ShadingModel::BlinnPhong;

                const json& specular = shader.at("specular");
                material.specular = parseVec3(
                    specular.is_object() ? specular.at("data") : specular
                );

                material.phongExp = shader.at("phongExp").get<float>();
                if (shader.contains("diffuseMap")) {
                    material.diffuseMap = filename.parent_path() / shader.at("diffuseMap").get<std::string>();
                }
                if (shader.contains("specularMap")) {
                    material.specularMap = filename.parent_path() / shader.at("specularMap").get<std::string>();
                }
            }
            else if (type != "Lambertian") {
                continue;
            }

            const json& diffuse = shader.at("diffuse");
            material.diffuse = parseVec3(
                diffuse.is_object() ? diffuse.at("data") : diffuse
            );

            materials[name] = material;
        }
    }

    for (const auto& shape : context.at("shape")) {
        MeshData mesh;
        mesh.spin = shape.value("spin", false);
        const std::string type = shape.value("type", shape.value("_type", ""));

        if (shape.contains("xform")) {
            mesh.modelMatrix = parseTransformData(shape.at("xform"));
        }

        if (shape.contains("shader")) {
            const json& shader = shape.at("shader");
            const std::string name =
                shader.value("ref", shader.value("_ref", ""));

            const auto material = materials.find(name);
            if (material == materials.end()) {
                throw std::runtime_error("Unknown or unsupported material: " + name);
            }

            mesh.material = material->second;
        }

        if (type == "mesh") {
            const auto objPath = filename.parent_path() /
                shape.at("file").get<std::string>();
            loadOBJ(objPath.lexically_normal(), mesh.vertices);
        }
        else if (type == "triangle") {
            const glm::vec3 v0 = parseVec3(shape.at("v0"));
            const glm::vec3 v1 = parseVec3(shape.at("v1"));
            const glm::vec3 v2 = parseVec3(shape.at("v2"));
            const glm::vec3 normal = glm::normalize(glm::cross(v1 - v0, v2 - v0));

            addVertex(mesh.vertices, v0, normal);
            addVertex(mesh.vertices, v1, normal);
            addVertex(mesh.vertices, v2, normal);
        }
        else if (type == "sphere") {
            glm::vec3 center(0.0f);
            if (shape.contains("center")) {
                center = parseVec3(shape.at("center"));
            }

            const float radius = shape.value("radius", 1.0f);
            const int subdivisions = shape.value("subdivisions", 3);

            mesh.vertices = buildSphereVertices(radius, subdivisions);
            mesh.modelMatrix = glm::translate(mesh.modelMatrix, center);
        }
        else {
            throw std::runtime_error("Unsupported OpenGL shape: " + type);
        }

        scene.meshes.push_back(std::move(mesh));
    }

    return scene;
}
