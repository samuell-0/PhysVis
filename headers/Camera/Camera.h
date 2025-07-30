#pragma once

#include "Mesh/Mesh.h"
#include <glad/glad.h>
#include <SDL3/SDL.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <functional>
#include "Window/Window.h"
#include "SceneNode/SceneNode.h"

class WindowSDL;
class SceneNode; // Forward declaration for target tracking

class Camera {
private:
    float CamSpeed    = 1.5f;
    float pitch       = 0.0f;
    float yaw         = 0.0f;
    float roll        = 0.0f; // Added for roll support
    float sensitivity = 0.1f;
    float fov         = 45.0f;
    float aspect;
    glm::vec3 TarPos;
    glm::vec3 Up;
    WindowSDL* window;
    SceneNode* targetNode = nullptr; // For Follow and Cinematic cameras
    glm::vec3 pivotPoint; // For Orbit camera
    glm::mat4 rollMatrix;
    float orbitDistance = 5.0f; // For Orbit camera

public:
    enum class CameraType { Free, Follow, Cinematic, Orbit };
    CameraType camType = CameraType::Free;

    Camera(const glm::vec3& camPos, const glm::vec3& target, const glm::vec3& up, WindowSDL* win, CameraType type = CameraType::Free);
    glm::mat4 GetTransform() const;
    void UpdateMovement(float delta);
    void ProcessEvent(const SDL_Event& event);
    void SetTargetNode(SceneNode* node) { targetNode = node; }
    void SetPivotPoint(const glm::vec3& pivot) { pivotPoint = pivot; }
    void SetOrbitDistance(float distance) { orbitDistance = distance; }

    glm::vec3 CamPos;

private:
    void updateDirection();
};