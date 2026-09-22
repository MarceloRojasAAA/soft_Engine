#include "camera.hpp"

#include <glm/gtc/type_ptr.hpp>

#include <imgui.h>

#include <algorithm>
#include <cmath>
#include <iostream>


Camera::Camera(
    GLFWwindow* window,
    glm::vec3 position,
    glm::vec3 worldUp,
    float yaw,
    float pitch
)
    : Position(position),
      Front(0.0f, 0.0f, -1.0f),
      Up(0.0f, 1.0f, 0.0f),
      Right(1.0f, 0.0f, 0.0f),
      WorldUp(worldUp),
      window(window),
      Yaw(yaw),
      Pitch(pitch),
      MovementSpeed(5.0f),
      MouseSensitivity(0.1f),
      FOV(45.0f),
      NearPlane(0.1f),
      FarPlane(100.0f),
      DeltaTime(0.0f),
      LastFrame(0.0f),
      LastX(0.0f),
      LastY(0.0f),
      FirstMouse(true)
{
    if (window == nullptr)
    {
        std::cerr
            << "Camera error: GLFW window pointer is null."
            << std::endl;

        return;
    }

    updateCameraVectors();

    glfwSetInputMode(
        window,
        GLFW_CURSOR,
        GLFW_CURSOR_NORMAL
    );

    double cursorX = 0.0;
    double cursorY = 0.0;

    glfwGetCursorPos(
        window,
        &cursorX,
        &cursorY
    );

    LastX =
        static_cast<float>(
            cursorX
        );

    LastY =
        static_cast<float>(
            cursorY
        );

    LastFrame =
        static_cast<float>(
            glfwGetTime()
        );
}


void Camera::Update()
{
    if (window == nullptr)
    {
        return;
    }

    const float currentFrame =
        static_cast<float>(
            glfwGetTime()
        );

    DeltaTime =
        currentFrame -
        LastFrame;

    LastFrame =
        currentFrame;

    DeltaTime =
        std::min(
            DeltaTime,
            0.1f
        );

    ImGuiIO& io =
        ImGui::GetIO();

    const bool rightMouseHeld =
        glfwGetMouseButton(
            window,
            GLFW_MOUSE_BUTTON_RIGHT
        ) ==
        GLFW_PRESS;

    const bool cameraActive =
        rightMouseHeld &&
        !io.WantCaptureMouse;

    const int currentCursorMode =
        glfwGetInputMode(
            window,
            GLFW_CURSOR
        );

    if (!cameraActive)
    {
        if (
            currentCursorMode !=
            GLFW_CURSOR_NORMAL
        )
        {
            glfwSetInputMode(
                window,
                GLFW_CURSOR,
                GLFW_CURSOR_NORMAL
            );
        }

        FirstMouse =
            true;

        return;
    }

    if (
        currentCursorMode !=
        GLFW_CURSOR_DISABLED
    )
    {
        glfwSetInputMode(
            window,
            GLFW_CURSOR,
            GLFW_CURSOR_DISABLED
        );

        FirstMouse =
            true;
    }

    double cursorX = 0.0;
    double cursorY = 0.0;

    glfwGetCursorPos(
        window,
        &cursorX,
        &cursorY
    );

    const float currentX =
        static_cast<float>(
            cursorX
        );

    const float currentY =
        static_cast<float>(
            cursorY
        );

    if (FirstMouse)
    {
        LastX =
            currentX;

        LastY =
            currentY;

        FirstMouse =
            false;
    }
    else
    {
        const float xOffset =
            currentX -
            LastX;

        const float yOffset =
            LastY -
            currentY;

        LastX =
            currentX;

        LastY =
            currentY;

        processMouseMovement(
            xOffset,
            yOffset
        );
    }

    if (!io.WantTextInput)
    {
        processKeyboard();
    }
}


void Camera::Apply(
    Shader& shader
)
{
    const glm::mat4 view =
        GetViewMatrix();

    const glm::mat4 projection =
        GetProjectionMatrix();

    const GLint viewLocation =
        glGetUniformLocation(
            shader.ID,
            "view"
        );

    const GLint projectionLocation =
        glGetUniformLocation(
            shader.ID,
            "projection"
        );

    if (viewLocation != -1)
    {
        glUniformMatrix4fv(
            viewLocation,
            1,
            GL_FALSE,
            glm::value_ptr(
                view
            )
        );
    }

    if (projectionLocation != -1)
    {
        glUniformMatrix4fv(
            projectionLocation,
            1,
            GL_FALSE,
            glm::value_ptr(
                projection
            )
        );
    }

    shader.setVec3(
        "cameraPosition",
        Position
    );
}


glm::mat4 Camera::GetViewMatrix() const
{
    return glm::lookAt(
        Position,
        Position + Front,
        Up
    );
}


glm::mat4 Camera::GetProjectionMatrix() const
{
    if (window == nullptr)
    {
        return glm::mat4(
            1.0f
        );
    }

    int width = 0;
    int height = 0;

    glfwGetFramebufferSize(
        window,
        &width,
        &height
    );

    width =
        std::max(
            width,
            1
        );

    height =
        std::max(
            height,
            1
        );

    const float aspectRatio =
        static_cast<float>(
            width
        ) /
        static_cast<float>(
            height
        );

    return glm::perspective(
        glm::radians(
            FOV
        ),
        aspectRatio,
        NearPlane,
        FarPlane
    );
}


void Camera::processKeyboard()
{
    if (window == nullptr)
    {
        return;
    }

    const float velocity =
        MovementSpeed *
        DeltaTime;

    if (
        glfwGetKey(
            window,
            GLFW_KEY_W
        ) ==
        GLFW_PRESS
    )
    {
        Position +=
            Front *
            velocity;
    }

    if (
        glfwGetKey(
            window,
            GLFW_KEY_S
        ) ==
        GLFW_PRESS
    )
    {
        Position -=
            Front *
            velocity;
    }

    if (
        glfwGetKey(
            window,
            GLFW_KEY_A
        ) ==
        GLFW_PRESS
    )
    {
        Position -=
            Right *
            velocity;
    }

    if (
        glfwGetKey(
            window,
            GLFW_KEY_D
        ) ==
        GLFW_PRESS
    )
    {
        Position +=
            Right *
            velocity;
    }

    if (
        glfwGetKey(
            window,
            GLFW_KEY_E
        ) ==
        GLFW_PRESS
    )
    {
        Position +=
            WorldUp *
            velocity;
    }

    if (
        glfwGetKey(
            window,
            GLFW_KEY_Q
        ) ==
        GLFW_PRESS
    )
    {
        Position -=
            WorldUp *
            velocity;
    }
}


void Camera::processMouseMovement(
    float xOffset,
    float yOffset
)
{
    xOffset *=
        MouseSensitivity;

    yOffset *=
        MouseSensitivity;

    Yaw +=
        xOffset;

    Pitch +=
        yOffset;

    Pitch =
        std::clamp(
            Pitch,
            -89.0f,
            89.0f
        );

    updateCameraVectors();
}


void Camera::updateCameraVectors()
{
    glm::vec3 direction;

    direction.x =
        std::cos(
            glm::radians(
                Yaw
            )
        ) *
        std::cos(
            glm::radians(
                Pitch
            )
        );

    direction.y =
        std::sin(
            glm::radians(
                Pitch
            )
        );

    direction.z =
        std::sin(
            glm::radians(
                Yaw
            )
        ) *
        std::cos(
            glm::radians(
                Pitch
            )
        );

    Front =
        glm::normalize(
            direction
        );

    Right =
        glm::normalize(
            glm::cross(
                Front,
                WorldUp
            )
        );

    Up =
        glm::normalize(
            glm::cross(
                Right,
                Front
            )
        );
}


void Camera::SetMovementSpeed(
    float speed
)
{
    MovementSpeed =
        std::max(
            speed,
            0.0f
        );
}


void Camera::SetMouseSensitivity(
    float sensitivity
)
{
    MouseSensitivity =
        std::max(
            sensitivity,
            0.0f
        );
}


void Camera::SetFOV(
    float fov
)
{
    FOV =
        std::clamp(
            fov,
            1.0f,
            90.0f
        );
}
