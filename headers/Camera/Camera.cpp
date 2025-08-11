#include "Camera.h"
Camera::Camera(WindowSDL* _window): window(_window), sensitivity(0.005f), fov(45.0f), aspect(_window->GetWidth() / _window->GetHeight())
                                    ,CamPos(glm::vec3(0, 0, 1)), orientation(glm::quatLookAt(glm::vec3(0, 0, -1), glm::vec3(0, 1, 0)))
{}
Camera::Camera(glm::vec3 _CamPos, WindowSDL* _window)
    : Camera(glm::quatLookAt(glm::vec3(0, 0, -1), glm::vec3(0, 1, 0)), _CamPos, _window)
{}
Camera::Camera(glm::quat _orientation, glm::vec3 _CamPos, WindowSDL* _window): orientation(_orientation), CamPos(_CamPos), window(_window), sensitivity(0.005f), fov(45.0f), aspect(_window->GetWidth() / _window->GetHeight()) 
{}
Camera::Camera(glm::vec3 _TarPos, glm::vec3 _Up, glm::vec3 _CamPos, WindowSDL* _window)
    : Camera(glm::quatLookAt(glm::normalize(_TarPos - _CamPos), _Up), _CamPos, _window)
{}
void Camera::ProcessEvent(const SDL_Event& event){
    static Uint64 last = 0;
    Uint64 now = SDL_GetTicks();
    float delta = (now - last) / 1000.f;
    last = now;
    const bool *state = window->state;
    glm::vec3 front = orientation * glm::vec3(0, 0, -1);
    glm::vec3 right = orientation * glm::vec3(1, 0, 0);
    glm::vec3 up    = orientation * glm::vec3(0, 1, 0);
    switch (event.type)
    {
    case SDL_EVENT_MOUSE_WHEEL:
        fov -= event.wheel.y * 2.0f;
        fov = glm::clamp(fov, 30.0f, 90.0f);
        break;
    case SDL_EVENT_MOUSE_MOTION:
        if (window->MouseCaptured || window->Dragging){
            float yaw_angle = event.motion.xrel * sensitivity;
            float pitch_angle = event.motion.yrel * sensitivity;

            glm::quat yawQuat = glm::angleAxis(yaw_angle, glm::vec3(0.0f, 1.0f, 0.0f));// we use global y-axis for yaw
            glm::quat pitchQuat = glm::angleAxis(pitch_angle, glm::vec3(1.0f, 0.0f, 0.0f));// we use global x-axis for pitch

            orientation = glm::normalize(orientation * yawQuat * pitchQuat);// we rotate by yaw and pitch first then rotate the whole to the camera orientation
        }
        break;
    case SDL_EVENT_KEY_DOWN:
        if (state[SDL_SCANCODE_A])
        {
            glm::quat rollQuat = glm::angleAxis(3*sensitivity, glm::vec3(0.0f, 0.0f, 1.0f));// we use TarPos/z-axis from the camera space for roll
            orientation = glm::normalize(orientation * rollQuat);
        }
        if (state[SDL_SCANCODE_D])
        {
            glm::quat rollQuat = glm::angleAxis(-3*sensitivity, glm::vec3(0.0f, 0.0f, 1.0f));
            orientation = glm::normalize(orientation * rollQuat);
        }
        if (state[SDL_SCANCODE_LEFT])
            CamPos -= right * sensitivity * delta;
        if (state[SDL_SCANCODE_RIGHT])
            CamPos += right * sensitivity * delta;
        if (state[SDL_SCANCODE_UP])
            CamPos += up * sensitivity * delta; // Use world up for vertical movement
        if (state[SDL_SCANCODE_DOWN])
            CamPos -= up * sensitivity * delta;
        if (state[SDL_SCANCODE_W])
            CamPos += front * sensitivity * delta;
        if (state[SDL_SCANCODE_S])
            CamPos -= front * sensitivity * delta;
        if (state[SDL_SCANCODE_ESCAPE] || state[SDL_SCANCODE_Q])
            exit(0);
        break;
    default:
        break;
    }
    // TarPos = glm::normalize(orientation * glm::vec3(0.0f, 0.0f, -1.0f));
    // Up     = glm::normalize(orientation * glm::vec3(0.0f, 1.0f, 0.0f));
}
glm::mat4 Camera::GetTransform(){
    return glm::mat4_cast(orientation);
}