#include <exception>
#include <iostream>

#include "SceneParser_JSON.h"
#include "Window.h"
#include "PerspectiveCamera.h"
#include "SceneRenderer.h"

#include <GLFW/glfw3.h>

int main(int argc, char* argv[])
{
    if (argc != 2) {
        std::cerr << "Usage: glfwExample.exe <scene.json>\n";
        return 1;
    }

    SceneData scene = loadScene(argv[1]);
        Window window(scene.width, scene.height);
        PerspectiveCamera camera(
            scene.cameraPosition, scene.viewDir,
            scene.focalLength, scene.imagePlaneWidth
        );
        SceneRenderer renderer(scene);

        GLFWwindow* handle = window.get();

        while (!glfwWindowShouldClose(handle)) {
            const double frameStart = glfwGetTime();

            int width, height;
            glfwGetFramebufferSize(handle, &width, &height);
            renderer.drawFrame(camera, width, height);

            glfwSwapBuffers(handle);
            glfwPollEvents();

            const float step = 0.05f;
            if (glfwGetKey(handle, GLFW_KEY_W) == GLFW_PRESS) {
                camera.move(step, 0.0f);
            }
            else if (glfwGetKey(handle, GLFW_KEY_A) == GLFW_PRESS) {
                camera.move(0.0f, -step);
            }
            else if (glfwGetKey(handle, GLFW_KEY_S) == GLFW_PRESS) {
                camera.move(-step, 0.0f);
            }
            else if (glfwGetKey(handle, GLFW_KEY_D) == GLFW_PRESS) {
                camera.move(0.0f, step);
            }

            if (glfwGetKey(handle, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
                glfwSetWindowShouldClose(handle, GLFW_TRUE);
            }

            if (glfwGetKey(handle, GLFW_KEY_T) == GLFW_PRESS) {
                const double elapsed = glfwGetTime() - frameStart;
                if (elapsed > 0.0) {
                    std::cout << "fps: " << 1.0 / elapsed << '\n';
                }
            }
        }
    return 0;
}