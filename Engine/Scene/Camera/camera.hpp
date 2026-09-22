#pragma once

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "../../../OpenGL/GL_shader.h"

class Camera
{
public:
    Camera(
        GLFWwindow* window,
        glm::vec3 position = glm::vec3(
            0.0f,
            0.0f,
            3.0f
        ),
        glm::vec3 worldUp = glm::vec3(
            0.0f,
            1.0f,
            0.0f
        ),
        float yaw = -90.0f,
        float pitch = 0.0f
    );

    // Call once every frame.
    void Update();

    // Sends view and projection matrices to the active shader.
    void Apply(Shader& shader);

    glm::mat4 GetViewMatrix() const;
    glm::mat4 GetProjectionMatrix() const;

    void SetMovementSpeed(float speed);
    void SetMouseSensitivity(float sensitivity);
    void SetFOV(float fov);

    glm::vec3 Position;
    glm::vec3 Front;
    glm::vec3 Up;
    glm::vec3 Right;
    glm::vec3 WorldUp;

private:
    GLFWwindow* window;

    float Yaw;
    float Pitch;

    float MovementSpeed;
    float MouseSensitivity;
    float FOV;

    float NearPlane;
    float FarPlane;

    float DeltaTime;
    float LastFrame;

    float LastX;
    float LastY;

    bool FirstMouse;

    void processKeyboard();

    void processMouseMovement(
        float xOffset,
        float yOffset
    );

    void updateCameraVectors();

    static void mouseCallback(
        GLFWwindow* window,
        double xpos,
        double ypos
    );
};
