#pragma once

#include <glm/glm.hpp>
#include <SDL3/SDL.h>
#include <glm/gtc/matrix_transform.hpp>
#include "Window/Window.h"
#include <glm/gtc/quaternion.hpp>

class WindowSDL;
class Camera {
    private:
        glm::quat orientation;
        WindowSDL* const window;
        float sensitivity;
        float fov;
        float aspect;
    public:
        glm::vec3 CamPos;
        Camera(WindowSDL* _window);
        Camera(glm::vec3 _CamPos, WindowSDL* _window);
        Camera(glm::quat _orientation, glm::vec3 _CamPos, WindowSDL* _window);
        // Camera(glm::vec3 _TarPos, glm::vec3 _Up, glm::vec3 _CamPos, WindowSDL* _window);
        void ProcessEvent(const SDL_Event& event);
        glm::mat4 GetTransform();
};