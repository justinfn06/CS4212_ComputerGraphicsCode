#pragma once

#include <vector>

#include "GLSL.h"
#include "glm/glm.hpp"

class PerspectiveCamera;
struct SceneData;

class SceneRenderer
{
public:
    explicit SceneRenderer(const SceneData& scene);
    ~SceneRenderer();

    SceneRenderer(const SceneRenderer&) = delete;
    SceneRenderer& operator=(const SceneRenderer&) = delete;

    void drawFrame(const PerspectiveCamera& camera, int width, int height);

private:
    struct MeshBuffers
    {
        GLuint vao = 0;
        GLuint vbo = 0;
        GLsizei vertexCount = 0;
        glm::mat4 modelMatrix{1.0f};
        glm::mat4 normalMatrix{1.0f};
        glm::vec3 diffuse{0.7f};
    };

    std::vector<MeshBuffers> meshes;
    glm::vec3 lightPosition;

    sivelab::GLSLObject shader;
    GLuint program = 0;

    GLint projMatrixID;
    GLint viewMatrixID;
    GLint modelMatrixID;
    GLint normalMatrixID;
    GLint lightPosWorldID;
    GLint diffuseComponentID;
};