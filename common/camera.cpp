#include <glfw3.h>
#include <glm/gtc/matrix_transform.hpp>
#include "camera.h"

using namespace glm;

Camera::Camera(GLFWwindow* window) : window(window) {
    position = vec3(0, 2, 15);
    horizontalAngle = 3.14f;
    verticalAngle = 0.15f;
    FoV = 70.0f;
    speed = 3.0f;
    mouseSpeed = 0.001f;
    fovSpeed = 1.5f;

    walkingAmplitude = 0.6f;
    walkingFrequency = 5.0f;
    walkingOffset = 0.0f;

    isRunning = false;
    keyPressedTime = 0.0;
    acceleration = 2.0f;
    maxSpeed = 5.0f;
}

void Camera::update() {
    // glfwGetTime is called only once, the first time this function is called
    static double lastTime = glfwGetTime();

    // Compute time difference between current and last frame
    double currentTime = glfwGetTime();
    float deltaTime = float(currentTime - lastTime);

    // Get mouse position
    double xPos, yPos;
    glfwGetCursorPos(window, &xPos, &yPos);

    int width, height;
    glfwGetWindowSize(window, &width, &height);

    // Reset mouse position for next frame
    glfwSetCursorPos(window, width / 2, height / 2);

    // Compute new horizontal and vertical angles, given windows size
    // and cursor position
    horizontalAngle += mouseSpeed * float(width / 2 - xPos);
    verticalAngle += mouseSpeed * float(height / 2 - yPos);

    // restriction on vertical angle
    const float maxLookDown = glm::radians(50.0f);
    const float maxLookUp = glm::radians(90.0f);
    verticalAngle = glm::clamp(verticalAngle, -maxLookDown, maxLookUp);

    // Right and up vectors of the camera coordinate system
    // use spherical coordinates
    vec3 direction(
        cos(verticalAngle) * sin(horizontalAngle),
        sin(verticalAngle),
        cos(verticalAngle) * cos(horizontalAngle)
    );

    // Right vector
    vec3 right(
        sin(horizontalAngle - 3.14f / 2.0f),
        0,
        cos(horizontalAngle - 3.14f / 2.0f)
    );

    // Up vector
    vec3 up = cross(right, direction);

    // fixed position on the y-axis 
    position.y = 0.0;

    // realistic walking effect
    float walkingOffsetSpeed = speed * walkingFrequency;
    walkingOffset += walkingOffsetSpeed * deltaTime;
    float walkingFactor = sin(walkingOffset) * walkingAmplitude;

    // Update camera position using the direction/right vectors
    // Move forward
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
        if (!isRunning) {
            if (glfwGetTime() - keyPressedTime > 3.0f) {
                isRunning = true;
                keyPressedTime = glfwGetTime();
            }
        }

        // calculation of speed based on how long the W key is pressed
        float elapsedTime = glfwGetTime() - keyPressedTime;
        speed = glm::min(speed + acceleration * deltaTime, maxSpeed);

        position += (direction + up * walkingFactor) * deltaTime * speed;
    }
    else {
        if (isRunning) {
            isRunning = false;
            speed = 3.0f; //reset speed when W is released
        }
    }
    // Move backward
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
        position -= (direction + up * walkingFactor) * deltaTime * speed;
    }
    // Strafe right
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
        //position += right * deltaTime * speed;
        horizontalAngle -= 0.2 * deltaTime * speed;
    }
    // Strafe left
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
        //position -= right * deltaTime * speed;
        horizontalAngle += 0.2 * deltaTime * speed;
    }

    // Handle zoom in/out effects
    if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS) {
        if (radians(FoV) > 0.1 + radians(fovSpeed * 20.0))
        FoV -= fovSpeed;
    }
    if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS) {
        if (radians(FoV) < 3.14 - radians(fovSpeed * 40.0))
        FoV += fovSpeed;
    }

    // Construct projection and view matrices
    projectionMatrix = perspective(radians(FoV), 4.0f / 3.0f, 0.1f, 100.0f);
    viewMatrix = lookAt(
        position,
        position + direction,
        up
    );
    
    // For the next frame, the "last time" will be "now"
    lastTime = currentTime;
}
