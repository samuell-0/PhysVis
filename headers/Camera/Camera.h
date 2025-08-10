#pragma once

#include "Mesh/Mesh.h"
#include <glad/glad.h>
#include <SDL3/SDL.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <functional>
#include "Window/Window.h"
#include "Utility/math/math.h"

class WindowSDL;
class Camera {
private:
    float CamSpeed    = 1.5f;
    float pitch       = 0.0f;
    float yaw         = 0.0f;
    Quaternion orientation;
    float sensitivity = 0.1f;
    float fov         = 45.0f;
    float aspect;
    glm::vec3 TarPos;
    glm::vec3 Up;
    WindowSDL* window;

public:
    Camera(const glm::vec3& camPos, const glm::vec3& target, const glm::vec3& up, WindowSDL* win);
    glm::mat4 GetTransform() const;
    void UpdateMovement(float delta) ;
    void ProcessEvent(const SDL_Event& event);

    glm::vec3 CamPos;
    void updateDirection();
};