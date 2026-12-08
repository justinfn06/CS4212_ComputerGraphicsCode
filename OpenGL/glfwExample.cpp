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

        bool spinning = false;
        bool spinKeyWasDown = false;
        float spinAngleDegrees = 0.0f;
        double previousFrameTime = glfwGetTime();

        while (!glfwWindowShouldClose(handle)) {
            const double frameStart = glfwGetTime();
            const float deltaTime = static_cast<float>(frameStart - previousFrameTime);
            previousFrameTime = frameStart;

            const bool spinKeyDown = glfwGetKey(handle, GLFW_KEY_R) == GLFW_PRESS;
            if (spinKeyDown && !spinKeyWasDown) {
                spinning = !spinning;
            }
            spinKeyWasDown = spinKeyDown;

            if (spinning) {
                spinAngleDegrees += 8000.0f * deltaTime;
            }

            int width, height;
            glfwGetFramebufferSize(handle, &width, &height);
            renderer.drawFrame(camera, width, height, spinAngleDegrees);

            glfwSwapBuffers(handle);
            glfwPollEvents();

            const float moveSpeed = 1.5f;
            const float lookSpeed = 60.0f;
            const float step = moveSpeed * deltaTime;
            const float turn = lookSpeed * deltaTime;

            float yaw = 0.0f;
            float pitch = 0.0f;

            if (glfwGetKey(handle, GLFW_KEY_LEFT) == GLFW_PRESS) {
                yaw -= turn;
            }
            if (glfwGetKey(handle, GLFW_KEY_RIGHT) == GLFW_PRESS) {
                yaw += turn;
            }
            if (glfwGetKey(handle, GLFW_KEY_UP) == GLFW_PRESS) {
                pitch += turn;
            }
            if (glfwGetKey(handle, GLFW_KEY_DOWN) == GLFW_PRESS) {
                pitch -= turn;
            }

            if (yaw != 0.0f || pitch != 0.0f) {
                camera.rotate(yaw, pitch);
            }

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
            if (glfwGetKey(handle, GLFW_KEY_T) == GLFW_PRESS) {
                const double elapsed = glfwGetTime() - frameStart;
                if (elapsed > 0.0) {
                    std::cout << "fps: " << 1.0 / elapsed << '\n';
                }
            }
        }
    return 0;
}
