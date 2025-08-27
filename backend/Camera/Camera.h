#pragma once

#include <glm/glm.hpp>
#include <cstdint>
#include "Window/Window.h"
#include <glm/gtc/quaternion.hpp>
#define MAX_CAMERA_COUNT 5
class WindowSDL;
class Camera {
    private:
        WindowSDL* window;
        glm::mat3 rotationMatrix;
    public:
        glm::quat orientation;
        glm::vec3 front;
        glm::vec3 right;
        glm::vec3 up;
        glm::vec3 CamPos;
        float minFov;
        float maxFov;
        float aspect;
        float movSensitivity;
        float mouSensitivity;
        float fov;
        bool clampFov;

        Camera(WindowSDL* _window);
        Camera(glm::vec3 _CamPos, WindowSDL* _window);
        Camera(glm::quat _orientation, glm::vec3 _CamPos, WindowSDL* _window);
        // Camera(glm::vec3 _TarPos, glm::vec3 _Up, glm::vec3 _CamPos, WindowSDL& _window);
        ~Camera();
        void UpdateOrientationVectors();
        void ProcessEvent(const SDL_Event& event);
        glm::mat4 GetTransform();
        
        static Camera* cameras[MAX_CAMERA_COUNT];
        static uint8_t inUse;
        static uint8_t camCount;
        static void Close();
};