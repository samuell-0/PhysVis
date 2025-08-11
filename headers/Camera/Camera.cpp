#include "Camera.h"

Camera::Camera(glm::vec3 _CamPos, WindowSDL* _window)
    : Camera(glm::quatLookAt(glm::vec3(0, 0, -1), glm::vec3(0, 1, 0)), _CamPos, _window)
{}

Camera::Camera(glm::quat _orientation, glm::vec3 _CamPos, WindowSDL* _window)
    : orientation(_orientation), CamPos(_CamPos), window(_window), sensitivity(0.5f), fov(45.0f), aspect(_window->GetWidth() / _window->GetHeight())
{}
Camera::Camera(WindowSDL* _window): window(_window), sensitivity(0.5f), fov(45.0f), aspect(_window->GetWidth() / _window->GetHeight())
                                    ,CamPos(glm::vec3(0, 0, 1)), orientation(glm::quatLookAt(glm::vec3(0, 0, -1), glm::vec3(0, 1, 0)))
{}
void Camera::ProcessEvent(const SDL_Event& event) {

    const bool* state = window->state;
    float dt = window->deltaTime;

    glm::vec3 front = orientation * glm::vec3(0, 0, -1);
    glm::vec3 right = orientation * glm::vec3(1, 0, 0);
    glm::vec3 up = orientation * glm::vec3(0, 1, 0);

    switch (event.type) {
    case SDL_EVENT_MOUSE_WHEEL:
        fov -= event.wheel.y * 2.0f;
        fov = glm::clamp(fov, 30.0f, 90.0f); // Uncomment if you want to clamp FOV
        break;
    case SDL_EVENT_MOUSE_MOTION:
        if (window->MouseCaptured || window->Dragging) {
            float yaw_angle = event.motion.xrel * sensitivity;
            float pitch_angle = event.motion.yrel * sensitivity;

            glm::quat yawQuat = glm::angleAxis(glm::radians(yaw_angle), glm::vec3(0.0f, 1.0f, 0.0f));
            glm::quat pitchQuat = glm::angleAxis(glm::radians(pitch_angle), glm::vec3(1.0f, 0.0f, 0.0f));

            orientation = glm::normalize(orientation * pitchQuat * yawQuat);
        }
        break;
    case SDL_EVENT_KEY_DOWN:
        if (state[SDL_SCANCODE_A]) orientation = glm::normalize(orientation * glm::angleAxis(glm::radians(1.0f), glm::vec3(0.0f, 0.0f, 1.0f)));
        if (state[SDL_SCANCODE_D]) orientation = glm::normalize(orientation * glm::angleAxis(glm::radians(1.0f), glm::vec3(0.0f, 0.0f, -1.0f)));
        if (state[SDL_SCANCODE_LEFT]) CamPos -= right * sensitivity * dt;
        if (state[SDL_SCANCODE_RIGHT]) CamPos += right * sensitivity * dt;
        if (state[SDL_SCANCODE_UP]) CamPos += up * sensitivity * dt;
        if (state[SDL_SCANCODE_DOWN]) CamPos -= up * sensitivity * dt;
        if (state[SDL_SCANCODE_W]) CamPos += front * sensitivity * dt;
        if (state[SDL_SCANCODE_S]) CamPos -= front * sensitivity * dt;
        if (state[SDL_SCANCODE_ESCAPE] || state[SDL_SCANCODE_Q]) exit(0);
        break;
    default:
        break;
    }
}

glm::mat4 Camera::GetTransform() {
    glm::vec3 front = orientation * glm::vec3(0, 0, -1); // Compute forward direction from quaternion
    glm::vec3 target = CamPos + front; // Target point is camera position + forward direction
    glm::vec3 up = orientation * glm::vec3(0, 1, 0); // Up direction from quaternion
    return glm::perspective(glm::radians(fov), aspect, 0.1f, 1000.0f) * 
           glm::lookAt(CamPos, target, up);
}