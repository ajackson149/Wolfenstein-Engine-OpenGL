#include "camera.h"
#include <GLFW/glfw3.h> // for key constants

// --- Constructor ---
Camera::Camera(glm::vec3 startPos, glm::vec3 upVec, float startYaw, float startPitch) : front(glm::vec3(0.0f, 0.0f, -1.0f)), movementSpeed(2.5f), mouseSensitivity(0.1f), zoom(60.0f) {
    position = startPos;
    worldUp = upVec;
    yaw = startYaw;
    pitch = startPitch;
    updateCameraVectors();
}

// --- Returns view matrix (used in MVP) ---
glm::mat4 Camera::getViewMatrix() const {
    // glm::lookAt constructs the view matrix using position and orientation
    return glm::lookAt(position, position + front, up);
}

// --- Keyboard input (WASD movement) ---
void Camera::processKeyboard(int key, float deltaTime) {
    float velocity = movementSpeed * deltaTime;

    if (key == GLFW_KEY_W)
        position += front * velocity;   // move forward
    if (key == GLFW_KEY_S)
        position -= front * velocity;   // move backward
    if (key == GLFW_KEY_A)
        position -= right * velocity;   // strafe left
    if (key == GLFW_KEY_D)
        position += right * velocity;   // strafe right
    if (key == GLFW_KEY_SPACE)
        position += up * velocity;
    if (key == GLFW_KEY_LEFT_SHIFT)
        position += -up * velocity;
}

// --- Mouse movement (yaw/pitch look) ---
void Camera::processMouseMovement(float xoffset, float yoffset, bool constrainPitch) {
    xoffset *= mouseSensitivity;
    yoffset *= mouseSensitivity;

    yaw += xoffset;
    pitch += yoffset;

    // prevent camera from flipping upside down
    if (constrainPitch) {
        if (pitch > 89.0f)  pitch = 89.0f;
        if (pitch < -89.0f) pitch = -89.0f;
    }

    updateCameraVectors();
}

// --- Mouse scroll (zoom in/out) ---
void Camera::processMouseScroll(float yoffset) {
    zoom -= yoffset;
    if (zoom < 15.0f) zoom = 15.0f;
    if (zoom > 90.0f) zoom = 90.0f;
}

// --- Recalculate orientation vectors ---
void Camera::updateCameraVectors() {
    // Convert spherical angles (yaw/pitch) into a direction vector
    glm::vec3 newFront;
    newFront.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
    newFront.y = sin(glm::radians(pitch));
    newFront.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
    front = glm::normalize(newFront);

    // Recalculate right and up vectors
    right = glm::normalize(glm::cross(front, worldUp));
    up = glm::normalize(glm::cross(right, front));
}
