#include "Camera.h"
Camera* Camera::cameras[MAX_CAMERA_COUNT] = { nullptr };
uint8_t Camera::inUse(0);
uint8_t Camera::camCount(0);

Camera::Camera(glm::vec3 _CamPos, WindowSDL* _window)
    :Camera(
        glm::quatLookAt(glm::vec3(0, 0, -1), glm::vec3(0, 1, 0)), 
        _CamPos, 
        _window
    )
{}

Camera::Camera(glm::quat _orientation, glm::vec3 _CamPos, WindowSDL* _window)

    : orientation(glm::normalize(_orientation)), 
    CamPos(_CamPos), window(_window), 
    mouSensitivity(10.0f), movSensitivity(1.0f), fov(45.0f),
    aspect(_window->GetWidth() / static_cast<float>(_window->GetHeight())), 
    clampFov(true), minFov(10.0f), maxFov(90.0f)

{
    cameras[camCount] = this;
    inUse = camCount;
    camCount++;
    UpdateOrientationVectors();
    window->camera = this;
}

Camera::Camera(WindowSDL* _window)
    :Camera(
        glm::quatLookAt(glm::vec3(0, 0, -1), glm::vec3(0, 1, 0)), 
        glm::vec3(0, 0, 1), 
        _window
    )
{
    // UpdateOrientationVectors();
}

Camera::~Camera() {
    // No dynamic memory to free, but if you had allocated resources, clean them up here
}
void Camera::Close(){
    for (int i = 0; i < MAX_CAMERA_COUNT; ++i) 
    if (cameras[i]) {
        delete cameras[i];
        cameras[i] = nullptr;
    }
}
void Camera::UpdateOrientationVectors() {
    // Convert quaternion to rotation matrix once
    rotationMatrix = glm::mat3_cast(orientation);
    // Cache direction vectors
    front = rotationMatrix * glm::vec3(0, 0, -1);
    right = rotationMatrix * glm::vec3(1, 0, 0);
    up = rotationMatrix * glm::vec3(0, 1, 0);
}

void Camera::ProcessEvent(const SDL_Event& event) {
    // Update aspect ratio in case window size changed
    aspect = window->GetWidth() / static_cast<float>(window->GetHeight());

    const bool* state = window->state;
    float movSpeed = movSensitivity * window->deltaTime; // Factor out common calculation
    float mouseSpeed = mouSensitivity * window->deltaTime;
    bool orientationChanged = false;

    switch (event.type) {
    case SDL_EVENT_MOUSE_WHEEL:
        fov -= event.wheel.y;
        if (clampFov) {
            fov = glm::clamp(fov, minFov, maxFov);
        }
        break;
    case SDL_EVENT_MOUSE_MOTION:
        if (window->MouseCaptured || window->Dragging) {
            float yaw_angle = event.motion.xrel * mouseSpeed;
            float pitch_angle = event.motion.yrel * mouseSpeed;

            glm::quat yawQuat = glm::angleAxis(glm::radians(yaw_angle), glm::vec3(0.0f, 1.0f, 0.0f));
            glm::quat pitchQuat = glm::angleAxis(glm::radians(pitch_angle), glm::vec3(1.0f, 0.0f, 0.0f));

            orientation = orientation * pitchQuat * yawQuat; // Order matters: apply yaw then pitch
            orientationChanged = true;
        }
        break;
    case SDL_EVENT_KEY_DOWN:
        if (state[SDL_SCANCODE_A]) {
            orientation = orientation * glm::angleAxis(glm::radians(1.0f), glm::vec3(0.0f, 0.0f, 1.0f));
            orientationChanged = true;
        }
        if (state[SDL_SCANCODE_D]) {
            orientation = orientation * glm::angleAxis(glm::radians(1.0f), glm::vec3(0.0f, 0.0f, -1.0f));
            orientationChanged = true;
        }
        if (state[SDL_SCANCODE_LEFT]) CamPos -= right * movSpeed;
        if (state[SDL_SCANCODE_RIGHT]) CamPos += right * movSpeed;
        if (state[SDL_SCANCODE_UP]) CamPos += up * movSpeed;
        if (state[SDL_SCANCODE_DOWN]) CamPos -= up * movSpeed;
        if (state[SDL_SCANCODE_W]) CamPos += front * movSpeed;
        if (state[SDL_SCANCODE_S]) CamPos -= front * movSpeed;

        break;
    default:
        break;
    }

    if (orientationChanged) {
        orientation = glm::normalize(orientation);
        UpdateOrientationVectors();
        // _updateTransform();
        
    }
}

glm::mat4 Camera::GetTransform() {
    glm::vec3 target = CamPos + front; // Use cached front vector
    // transform = glm::perspective(glm::radians(fov), aspect, 0.1f, 1000.0f) *
    //        glm::lookAt(CamPos, target, up); // Use cached up vector
    return glm::perspective(glm::radians(fov), aspect, 0.1f, 1000.0f) *
           glm::lookAt(CamPos, target, up); // Use cached up vector
}