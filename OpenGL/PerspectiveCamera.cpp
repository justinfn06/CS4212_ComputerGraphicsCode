#include "PerspectiveCamera.h"

#include <cmath>

#include "glm/gtc/matrix_transform.hpp"

PerspectiveCamera::PerspectiveCamera(glm::vec3 position, glm::vec3 viewDir,
                                     float focalLength, float imagePlaneWidth)
    : position(position),
      forward(glm::normalize(viewDir)),
      right(glm::normalize(glm::cross(forward, up))),
      focalLength(focalLength),
      imagePlaneWidth(imagePlaneWidth)
{
}

void PerspectiveCamera::move(float forwardAmount, float rightAmount)
{
    position += forward * forwardAmount + right * rightAmount;
}

glm::mat4 PerspectiveCamera::viewMatrix() const
{
    return glm::lookAt(position, position + forward, up);
}

glm::mat4 PerspectiveCamera::projectionMatrix(float aspect) const
{
    const float imagePlaneHeight = imagePlaneWidth / aspect;
    const float verticalFov =
        2.0f * std::atan(imagePlaneHeight / (2.0f * focalLength));

    return glm::perspective(verticalFov, aspect, 0.05f, 100.0f);
}