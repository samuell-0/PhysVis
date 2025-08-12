#pragma once

#include <glm/glm.hpp>
#include <SDL3/SDL.h>
#include <glm/gtc/matrix_transform.hpp>
#include "Window/Window.h"
#include <glm/gtc/quaternion.hpp>

class WindowSDL;
class Camera {
    private:
        
        WindowSDL* const window;


        glm::mat3 rotationMatrix;

        
    public:
        float minFov;
        float maxFov;
        bool clampFov;
        float aspect;
        float sensitivity;
        float fov;
        glm::vec3 front, right, up;
        glm::vec3 CamPos;
        glm::quat orientation;
        Camera(WindowSDL* _window);
        Camera(glm::vec3 _CamPos, WindowSDL* _window);
        Camera(glm::quat _orientation, glm::vec3 _CamPos, WindowSDL* _window);
        // Camera(glm::vec3 _TarPos, glm::vec3 _Up, glm::vec3 _CamPos, WindowSDL* _window);
        void UpdateOrientationVectors();
        void ProcessEvent(const SDL_Event& event);
        glm::mat4 GetTransform();
};