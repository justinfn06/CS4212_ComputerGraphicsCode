#include "SceneRenderer.h"

#include <stdexcept>

#include "glm/gtc/type_ptr.hpp"
#include "SceneParser_JSON.h"
#include "PerspectiveCamera.h"

SceneRenderer::SceneRenderer(const SceneData& scene)
    : lightPosition(scene.lightPosition)
{
    meshes.reserve(scene.meshes.size());

    shader.addShader("vertexShader_PrepForPerFragment.glsl",
                     sivelab::GLSLObject::VERTEX_SHADER);
    shader.addShader("fragmentShader_Lambertian.glsl",
                     sivelab::GLSLObject::FRAGMENT_SHADER);

    program = shader.createProgram();
    if (program == 0) {
        throw std::runtime_error("Shader program linking failed.");
    }

    projMatrixID = shader.createUniform("projMatrix");
    viewMatrixID = shader.createUniform("viewMatrix");
    modelMatrixID = shader.createUniform("modelMatrix");
    normalMatrixID = shader.createUniform("normalMatrix");
    lightPosWorldID = shader.createUniform("lightPosWorld");
    diffuseComponentID = shader.createUniform("diffuseComponent");

    glEnable(GL_DEPTH_TEST);

    for (const MeshData& mesh : scene.meshes) {
        MeshBuffers& buffers = meshes.emplace_back();
        buffers.vertexCount = static_cast<GLsizei>(mesh.vertices.size() / 6);
        buffers.modelMatrix = mesh.modelMatrix;
        buffers.normalMatrix = glm::transpose(glm::inverse(mesh.modelMatrix));
        buffers.diffuse = mesh.diffuse;

        glGenVertexArrays(1, &buffers.vao);
        glBindVertexArray(buffers.vao);

        glGenBuffers(1, &buffers.vbo);
        glBindBuffer(GL_ARRAY_BUFFER, buffers.vbo);
        glBufferData(GL_ARRAY_BUFFER, mesh.vertices.size() * sizeof(float),
                     mesh.vertices.data(), GL_STATIC_DRAW);

        const GLsizei stride = 6 * sizeof(float);

        glEnableVertexAttribArray(0);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, nullptr);

        glEnableVertexAttribArray(1);
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, stride,
                              reinterpret_cast<const void*>(3 * sizeof(float)));
    }

    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

SceneRenderer::~SceneRenderer()
{
    for (const MeshBuffers& mesh : meshes) {
        glDeleteVertexArrays(1, &mesh.vao);
        glDeleteBuffers(1, &mesh.vbo);
    }

    glDeleteProgram(program);
}

void SceneRenderer::drawFrame(const PerspectiveCamera& camera,
                              int width, int height)
{
    if (width <= 0 || height <= 0) {
        return;
    }

    glViewport(0, 0, width, height);
    glClearColor(0.5f, 0.5f, 0.5f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    const float aspect = static_cast<float>(width) / height;
    const glm::mat4 projection = camera.projectionMatrix(aspect);
    const glm::mat4 view = camera.viewMatrix();

    shader.activate();

    glUniformMatrix4fv(projMatrixID, 1, GL_FALSE, glm::value_ptr(projection));
    glUniformMatrix4fv(viewMatrixID, 1, GL_FALSE, glm::value_ptr(view));
    glUniform4f(lightPosWorldID, lightPosition.x, lightPosition.y,
                lightPosition.z, 1.0f);

    for (const MeshBuffers& mesh : meshes) {
        glUniformMatrix4fv(modelMatrixID, 1, GL_FALSE,
                           glm::value_ptr(mesh.modelMatrix));
        glUniformMatrix4fv(normalMatrixID, 1, GL_FALSE,
                           glm::value_ptr(mesh.normalMatrix));
        glUniform3fv(diffuseComponentID, 1, glm::value_ptr(mesh.diffuse));

        glBindVertexArray(mesh.vao);
        glDrawArrays(GL_TRIANGLES, 0, mesh.vertexCount);
    }

    glBindVertexArray(0);
    shader.deactivate();
}