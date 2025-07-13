#pragma once

#include "Object/Object.h"
#include <glad/glad.h>
#include <SDL3/SDL.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <functional>
#include "Window/Window.h"

class WindowSDL;
class Camera {
private:
    float CamSpeed    = 2.5f;
    float pitch       = 0.0f;
    float yaw         = 0.0f;
    float sensitivity = 0.1f;
    float fov         = 45.0f;
    float aspect;
    glm::vec3 CamPos;
    glm::vec3 TarPos;
    glm::vec3 Up;
    WindowSDL* window;

public:
    Camera(const glm::vec3& camPos, const glm::vec3& target, const glm::vec3& up, WindowSDL* win);
    glm::mat4 GetTransform() const;
    void UpdateMovement(const bool* state, float delta) ;
    void ProcessEvent(const SDL_Event& event, bool& quit);
private:
    void updateDirection();
};