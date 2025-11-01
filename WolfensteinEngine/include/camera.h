#pragma once
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

// A simple free-fly / FPS-style camera
class Camera {
public:
    // --- Camera attributes ---
    glm::vec3 position;   // World position of the camera
    glm::vec3 front;      // Direction camera is looking
    glm::vec3 up;         // World-space "up" vector
    glm::vec3 right;      // Derived right vector
    glm::vec3 worldUp;    // Constant world up (0,1,0)

    // --- Euler angles ---
    float yaw;            // rotation around Y-axis (left/right)
    float pitch;          // rotation around X-axis (up/down)

    // --- Settings ---
    float movementSpeed;
    float mouseSensitivity;
    float zoom;           // FOV in degrees

    // --- Constructor ---
    Camera(glm::vec3 startPos = glm::vec3(0.0f, 0.0f, 3.0f),
        glm::vec3 upVec = glm::vec3(0.0f, 1.0f, 0.0f),
        float startYaw = -90.0f, float startPitch = 0.0f);

    // Returns the 4x4 view matrix used by shaders
    glm::mat4 getViewMatrix() const;

    // Processes WASD-style input
    void processKeyboard(int key, float deltaTime);

    // Processes mouse input (x/y movement)
    void processMouseMovement(float xoffset, float yoffset, bool constrainPitch = true);

    // Processes mouse scroll (zoom/FOV)
    void processMouseScroll(float yoffset);

private:
    // Updates front/right/up vectors based on yaw & pitch
    void updateCameraVectors();
};
