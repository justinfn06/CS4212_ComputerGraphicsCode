#pragma once

#include <vector>
#include "SceneParser_JSON.h"

#include "GLSL.h"
#include "glm/glm.hpp"

class PerspectiveCamera;

class SceneRenderer
{
public:
    explicit SceneRenderer(const SceneData& scene);
    ~SceneRenderer();

    SceneRenderer(const SceneRenderer&) = delete;
    SceneRenderer& operator=(const SceneRenderer&) = delete;

    void drawFrame(const PerspectiveCamera& camera, int width, int height,
                   float spinAngleDegrees);

private:
    struct MeshBuffers
    {
        GLuint vao = 0;
        GLuint vbo = 0;
        GLsizei vertexCount = 0;
        glm::mat4 modelMatrix{1.0f};
        glm::mat4 normalMatrix{1.0f};
        MaterialData material;
        GLuint diffuseTexture = 0;
        GLuint specularTexture = 0;
        bool spin = false;
    };

    std::vector<MeshBuffers> meshes;
    glm::vec3 lightPosition;

    sivelab::GLSLObject shader;
    struct ShaderProgram
    {
        explicit ShaderProgram(const char* fragmentFile);
        ~ShaderProgram();

        ShaderProgram(const ShaderProgram&) = delete;
        ShaderProgram& operator=(const ShaderProgram&) = delete;

        GLuint id;
        GLint projection;
        GLint view;
        GLint model;
        GLint normal;
        GLint lightPosition;
        GLint diffuse;
        GLint cameraPosition;
        GLint specular;
        GLint phongExp;
        GLint diffuseMap;
        GLint useDiffuseMap;
        GLint specularMap;
        GLint useSpecularMap;
    };

    ShaderProgram lambertianProgram;
    ShaderProgram blinnPhongProgram;
};
