
#include "Camera.h"

Camera::Camera(const glm::vec3 &camPos, const glm::vec3 &target, const glm::vec3 &up, WindowSDL *win)
    : CamPos(camPos), TarPos(glm::normalize(target)), Up(up), window(win), 
      orientation(Quaternion(1.0, 0.0, 0.0, 0.0))
{
    aspect = win->GetWidth() / win->GetHeight();
    updateDirection();
    window->SetCamera(this);
}

// Process SDL events for camera control
void Camera::ProcessEvent(const SDL_Event &event)
{
    
    switch (event.type)
    {
    case SDL_EVENT_MOUSE_WHEEL:
        fov -= event.wheel.y;
        fov = glm::clamp(fov, 1.0f, 45.0f);
        break;
    case SDL_EVENT_MOUSE_MOTION:
        if (window->MouseCaptured || window->Dragging)
        {
            yaw -= event.motion.xrel * sensitivity;
            pitch -= event.motion.yrel * sensitivity;
            pitch = glm::clamp(pitch, -89.0f, 89.0f);
        }
        break;
    case SDL_EVENT_KEY_DOWN:
        if (window->state[SDL_SCANCODE_A]){}
        if (window->state[SDL_SCANCODE_D]){}
    default:
        break;
    }
    updateDirection();
}

// Update camera movement using SDL3's keyboard state (bool array)
void Camera::UpdateMovement(float delta)
{
    bool const* state = window->state; // Get the current keyboard state
    glm::vec3 front = glm::normalize(TarPos);
    glm::vec3 right = glm::normalize(glm::cross(front, Up));

    if (state[SDL_SCANCODE_LEFT])
        CamPos -= right * CamSpeed * delta;
    if (state[SDL_SCANCODE_RIGHT])
        CamPos += right * CamSpeed * delta;
    if (state[SDL_SCANCODE_UP])
        CamPos = CamPos + CamSpeed * delta * Up;
    if (state[SDL_SCANCODE_DOWN])
        CamPos = CamPos - CamSpeed * delta * Up;
    if (state[SDL_SCANCODE_W])
        CamPos += front * CamSpeed * delta;
    if (state[SDL_SCANCODE_S])
        CamPos -= front * CamSpeed * delta;
    if (state[SDL_SCANCODE_ESCAPE] || state[SDL_SCANCODE_Q])
        exit(0);
}

glm::mat4 Camera::GetTransform() const
{
    return glm::perspective(glm::radians(fov), aspect, 0.1f, 1000.0f) * glm::lookAt(CamPos, CamPos + TarPos, Up);
}

void Camera::updateDirection()
{
    TarPos = TarPos * orientation.ToMatrix();
    Up = Up * orientation.ToMatrix();

    TarPos = glm::normalize(TarPos);
    Up = glm::normalize(Up);
}

