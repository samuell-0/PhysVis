#pragma once

#include <glm/glm.hpp>
// #include <SDL3/SDL.h>
// #include <glm/gtc/matrix_transform.hpp>
#include "Window/Window.h"
#include <glm/gtc/quaternion.hpp>
#define MAX_CAMERA_COUNT 5
class WindowSDL;
class Camera {
    private:
        WindowSDL& window;
        glm::mat3 rotationMatrix;
    public:
        float minFov;
        float maxFov;
        bool clampFov;
        float aspect;
        float movSensitivity;
        float mouSensitivity;
        float fov;
        glm::vec3 front, right, up;
        glm::vec3 CamPos;
        glm::quat orientation;
        Camera(WindowSDL& _window);
        Camera(glm::vec3 _CamPos, WindowSDL& _window);
        Camera(glm::quat _orientation, glm::vec3 _CamPos, WindowSDL& _window);
        // Camera(glm::vec3 _TarPos, glm::vec3 _Up, glm::vec3 _CamPos, WindowSDL& _window);
        ~Camera();
        void UpdateOrientationVectors();
        void ProcessEvent(const SDL_Event& event);
        void _updateTransform();
        
        static glm::mat4 transform;
        static Camera* cameras[MAX_CAMERA_COUNT];
        static int inUse;
        static int camCount;
        static void Close();
};