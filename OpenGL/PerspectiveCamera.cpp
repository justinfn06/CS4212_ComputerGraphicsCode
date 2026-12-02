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

void PerspectiveCamera::rotate(float yawDegrees, float pitchDegrees)
{
    float yaw = std::atan2(forward.x, -forward.z);
    float pitch = std::asin(glm::clamp(forward.y, -1.0f, 1.0f));

    yaw += glm::radians(yawDegrees);
    pitch += glm::radians(pitchDegrees);

    const float pitchLimit = glm::radians(89.0f);
    pitch = glm::clamp(pitch, -pitchLimit, pitchLimit);

    const float horizontal = std::cos(pitch);
    forward = glm::vec3(
        std::sin(yaw) * horizontal,
        std::sin(pitch),
        -std::cos(yaw) * horizontal
    );

    right = glm::normalize(glm::cross(forward, up));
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