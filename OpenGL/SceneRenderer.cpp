#include "SceneRenderer.h"

#include <stdexcept>

#include "glm/gtc/type_ptr.hpp"
#include "SceneParser_JSON.h"
#include "PerspectiveCamera.h"

SceneRenderer::ShaderProgram::ShaderProgram(const char* fragmentFile)
{
    sivelab::GLSLObject shader;
    shader.addShader("vertexShader_PrepForPerFragment.glsl",
                     sivelab::GLSLObject::VERTEX_SHADER);
    shader.addShader(fragmentFile, sivelab::GLSLObject::FRAGMENT_SHADER);

    id = shader.createProgram();
    if (id == 0) {
        throw std::runtime_error(
            std::string("Could not link shader program for ") + fragmentFile
        );
    }

    projection = shader.createUniform("projMatrix");
    view = shader.createUniform("viewMatrix");
    model = shader.createUniform("modelMatrix");
    normal = shader.createUniform("normalMatrix");
    lightPosition = shader.createUniform("lightPosWorld");
    diffuse = shader.createUniform("diffuseComponent");
    cameraPosition = shader.createUniform("cameraPosWorld");
    specular = shader.createUniform("specularComponent");
    phongExp = shader.createUniform("phongExponent");
}

SceneRenderer::ShaderProgram::~ShaderProgram()
{
    glDeleteProgram(id);
}

SceneRenderer::SceneRenderer(const SceneData& scene)
    : lightPosition(scene.lightPosition),
      lambertianProgram("fragmentShader_Lambertian.glsl"),
      blinnPhongProgram("fragmentShader_BlinnPhong.glsl")
{
    meshes.reserve(scene.meshes.size());

    glEnable(GL_DEPTH_TEST);

    for (const MeshData& mesh : scene.meshes) {
        MeshBuffers& buffers = meshes.emplace_back();
        buffers.vertexCount = static_cast<GLsizei>(mesh.vertices.size() / 6);
        buffers.modelMatrix = mesh.modelMatrix;
        buffers.normalMatrix = glm::transpose(glm::inverse(mesh.modelMatrix));
        buffers.material = mesh.material;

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
    const glm::vec3 cameraPosition = camera.worldPosition();
    const ShaderProgram* activeProgram = nullptr;

    for (const MeshBuffers& mesh : meshes) {
        const MaterialData& material = mesh.material;
        const ShaderProgram& program =
            material.model == ShadingModel::BlinnPhong
                ? blinnPhongProgram
                : lambertianProgram;

        if (activeProgram != &program) {
            glUseProgram(program.id);

            glUniformMatrix4fv(program.projection, 1, GL_FALSE,
                               glm::value_ptr(projection));
            glUniformMatrix4fv(program.view, 1, GL_FALSE,
                               glm::value_ptr(view));
            glUniform4f(program.lightPosition, lightPosition.x, lightPosition.y,
                        lightPosition.z, 1.0f);

            if (program.cameraPosition >= 0) {
                glUniform3fv(program.cameraPosition, 1,
                             glm::value_ptr(cameraPosition));
            }

            activeProgram = &program;
        }

        glUniformMatrix4fv(program.model, 1, GL_FALSE,
                           glm::value_ptr(mesh.modelMatrix));
        glUniformMatrix4fv(program.normal, 1, GL_FALSE,
                           glm::value_ptr(mesh.normalMatrix));
        glUniform3fv(program.diffuse, 1, glm::value_ptr(material.diffuse));

        if (material.model == ShadingModel::BlinnPhong) {
            glUniform3fv(program.specular, 1, glm::value_ptr(material.specular));
            glUniform1f(program.phongExp, material.phongExp);
        }

        glBindVertexArray(mesh.vao);
        glDrawArrays(GL_TRIANGLES, 0, mesh.vertexCount);
    }

    glBindVertexArray(0);
    glUseProgram(0);
}