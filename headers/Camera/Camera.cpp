#include "Camera.h"

Camera::Camera(const glm::vec3 &camPos, const glm::vec3 &target, const glm::vec3 &up, WindowSDL *win, CameraType type)
    : CamPos(camPos), TarPos(glm::normalize(target)), Up(up), window(win), camType(type), roll(0.0f)
{
    aspect = win->GetWidth() / win->GetHeight();
    updateDirection();
    window->SetCamera(this);
}

void Camera::ProcessEvent(const SDL_Event &event)
{
    switch (event.type)
    {
    case SDL_EVENT_MOUSE_WHEEL:
        if (camType == CameraType::Orbit) {
            orbitDistance -= event.wheel.y * 0.5f;
            orbitDistance = glm::clamp(orbitDistance, 1.0f, 20.0f);
        } else {
            fov -= event.wheel.y;
            fov = glm::clamp(fov, 1.0f, 45.0f);
        }
        break;
    case SDL_EVENT_MOUSE_MOTION:
        if (window->MouseCaptured || window->Dragging)
        {
            // Adjust mouse input for roll to keep dragging in screen space
            float cosRoll = cos(glm::radians(roll));
            float sinRoll = -sin(glm::radians(roll));
            // Rotate mouse input by inverse roll
            float adjustedXrel = event.motion.xrel * cosRoll + event.motion.yrel * sinRoll;
            float adjustedYrel = -event.motion.xrel * sinRoll + event.motion.yrel * cosRoll;

            yaw -= adjustedXrel * sensitivity;
            pitch -= adjustedYrel * sensitivity;
            pitch = glm::clamp(pitch, -89.0f, 89.0f);
        }
        break;
    default:
        break;
    }
    updateDirection();
}

void Camera::UpdateMovement(float delta)
{
    const bool* state = SDL_GetKeyboardState(nullptr);

    glm::vec3 front = glm::normalize(TarPos);
    glm::vec3 right = glm::normalize(glm::cross(front, Up));

    if (camType == CameraType::Free) {
        if (state[SDL_SCANCODE_D]) {
            roll -= 0.3f; // Roll clockwise
        }
        if (state[SDL_SCANCODE_A]) {
            roll += 0.3f; // Roll counterclockwise
        }
        if (state[SDL_SCANCODE_LEFT])
            CamPos -= right * CamSpeed * delta;
        if (state[SDL_SCANCODE_RIGHT])
            CamPos += right * CamSpeed * delta;
        if (state[SDL_SCANCODE_W])
            CamPos += front * CamSpeed * delta;
        if (state[SDL_SCANCODE_S])
            CamPos -= front * CamSpeed * delta;
        if (state[SDL_SCANCODE_UP])
            CamPos += Up * CamSpeed * delta;
        if (state[SDL_SCANCODE_DOWN])
            CamPos -= Up * CamSpeed * delta;
    } else if (camType == CameraType::Follow && targetNode) {
        glm::vec3 targetPos = targetNode->GetWorldTransform()[3]; // Extract translation
        glm::vec3 offset = glm::vec3(0.0f, 2.0f, -5.0f); // Behind and above target
        CamPos = targetPos + offset; // Simple follow without damping
        TarPos = glm::normalize(targetPos - CamPos);
    } else if (camType == CameraType::Cinematic && targetNode) {
        // Placeholder for keyframe-based movement (simplified follow for now)
        glm::vec3 targetPos = targetNode->GetWorldTransform()[3];
        CamPos = targetPos + glm::vec3(0.0f, 3.0f, -7.0f); // Fixed offset
        TarPos = glm::normalize(targetPos - CamPos);
    } else if (camType == CameraType::Orbit) {
        // Position camera around pivot point
        CamPos = pivotPoint + glm::vec3(
            orbitDistance * sin(glm::radians(yaw)) * cos(glm::radians(pitch)),
            orbitDistance * sin(glm::radians(pitch)),
            orbitDistance * cos(glm::radians(yaw)) * cos(glm::radians(pitch))
        );
        TarPos = glm::normalize(pivotPoint - CamPos);
    }

    if (state[SDL_SCANCODE_ESCAPE])
        exit(0);

    updateDirection();
}

glm::mat4 Camera::GetTransform() const
{
    return glm::perspective(glm::radians(fov), aspect, 0.1f, 1000.0f) * glm::lookAt(CamPos, CamPos + TarPos, Up);
}

void Camera::updateDirection()
{
    // Compute forward direction (TarPos) based on yaw and pitch
    TarPos.x = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
    TarPos.y = -sin(glm::radians(pitch));
    TarPos.z = -cos(glm::radians(yaw)) * cos(glm::radians(pitch));
    TarPos = glm::normalize(TarPos);

    // Compute Up vector: Start with world up (0, 1, 0), then apply yaw, pitch, and roll
    glm::vec3 worldUp(0.0f, 1.0f, 0.0f);
    glm::mat4 rotation = glm::rotate(glm::mat4(1.0f), glm::radians(yaw), glm::vec3(0.0f, 1.0f, 0.0f)); // Yaw
    rotation = glm::rotate(rotation, glm::radians(pitch), glm::normalize(glm::cross(TarPos, worldUp))); // Pitch
    rotation = glm::rotate(rotation, glm::radians(roll), TarPos); // Roll
    Up = glm::normalize(glm::vec3(rotation * glm::vec4(worldUp, 0.0f)));
}