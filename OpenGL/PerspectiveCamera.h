#pragma once

#include "glm/glm.hpp"

class PerspectiveCamera
{
public:
    glm::vec3 worldPosition() const { return position; }
    
    PerspectiveCamera(glm::vec3 position, glm::vec3 viewDir,
                      float focalLength, float imagePlaneWidth);

    void move(float forwardAmount, float rightAmount);

    void rotate(float yawDegrees, float pitchDegrees);

    glm::mat4 viewMatrix() const;
    glm::mat4 projectionMatrix(float aspect) const;

private:
    glm::vec3 position;
    glm::vec3 forward;
    glm::vec3 up{0.0f, 1.0f, 0.0f};
    glm::vec3 right;

    float focalLength;
    float imagePlaneWidth;
};