#pragma once

#include "Shader/shader.h"
#include "Object/Object.h"
#include <glad/glad.h>
#include <SDL3/SDL.h>
#define STB_IMAGE_IMPLEMENTATION
#include "Loader/stb_image.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "imgui.h"
#include "imgui_impl_sdl3.h"
#include "imgui_impl_opengl3.h"
#include <iostream>
#include <functional>

inline float getaspect(){
    SDL_DisplayID displayID = SDL_GetPrimaryDisplay();
    const SDL_DisplayMode* mode = SDL_GetCurrentDisplayMode(displayID);

    if (!mode) {
        SDL_Log("SDL_GetCurrentDisplayMode Error: %s", SDL_GetError());
    } else {
        int width = mode->w;
        int height = mode->h;
        std::cout << "w " << width << " h " << height << std::endl;
    }
    return static_cast<float>(mode->w) / static_cast<float>(mode->h);
}
// -----------------------------------------------------------------------------
// Camera class
// -----------------------------------------------------------------------------
class WindowSDL;
class Camera {
private:
    float CamSpeed    = 2.5f;
    float pitch       = 0.0f;
    float yaw         = 0.0f;
    float sensitivity = 0.1f;
    float fov         = 45.0f;
    float aspect;
    glm::vec3 CamPos;
    glm::vec3 TarPos;
    glm::vec3 Up;
    WindowSDL* window;

public:
    Camera(const glm::vec3& camPos,
           const glm::vec3& target,
           const glm::vec3& up,
           WindowSDL* win)
        : CamPos(camPos), TarPos(glm::normalize(target)), Up(up), window(win)
    {
        aspect = getaspect();
        updateDirection();
        window->SetCamera(this);
        
    }

    // Process SDL events for camera control
    void ProcessEvent(const SDL_Event& event, bool& quit) {
        switch (event.type) {
        case SDL_EVENT_QUIT:
            quit = true;
            break;
        case SDL_EVENT_MOUSE_WHEEL:
            fov -= event.wheel.y;
            fov = glm::clamp(fov, 1.0f, 45.0f);
            break;
        case SDL_EVENT_MOUSE_MOTION:
            if (window->GetMouseState()){
            yaw   -= event.motion.xrel * sensitivity;
            pitch -= event.motion.yrel * sensitivity;
            pitch = glm::clamp(pitch, -89.0f, 89.0f);
            }
            updateDirection();
            break;
        // case SDL_EVENT_MOUSE_BUTTON_DOWN:
        //     if (event.button.clicks == 2)

        default:
            break;
        }
    }

    // Update camera movement using SDL3's keyboard state (bool array)
    void UpdateMovement(const bool* state, float delta) {
        glm::vec3 front = glm::normalize(TarPos);
        glm::vec3 right = glm::normalize(glm::cross(front, Up));

        if (state[SDL_SCANCODE_A] || state[SDL_SCANCODE_LEFT])  CamPos -= right * CamSpeed * delta;
        if (state[SDL_SCANCODE_D] || state[SDL_SCANCODE_RIGHT]) CamPos += right * CamSpeed * delta;
        if (state[SDL_SCANCODE_W])                              CamPos += front * CamSpeed * delta;
        if (state[SDL_SCANCODE_S])                              CamPos -= front * CamSpeed * delta;
        if (state[SDL_SCANCODE_UP])                             CamPos = CamPos + CamSpeed * delta * Up;
        if (state[SDL_SCANCODE_DOWN])                           CamPos = CamPos - CamSpeed * delta * Up;
        if (state[SDL_SCANCODE_ESCAPE] || state[SDL_SCANCODE_Q]) exit(0);
    }

    // Return combined projection-view matrix
    glm::mat4 GetTransform() const {
        glm::mat4 proj = glm::perspective(glm::radians(fov), aspect, 0.1f, 1000.0f);
        glm::mat4 view = glm::lookAt(CamPos, CamPos + TarPos, Up);
        // return proj * view;
        return glm::perspective(glm::radians(fov), aspect, 0.1f, 1000.0f) * glm::lookAt(CamPos, CamPos + TarPos, Up);
    }

private:
    void updateDirection() {

        TarPos.z = -cos(glm::radians(yaw)) * cos(glm::radians(pitch));
        TarPos.y = -sin(glm::radians(pitch));
        TarPos.x = sin(glm::radians(yaw)) * cos(glm::radians(pitch));

        // TarPos.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
        // TarPos.y = sin(glm::radians(pitch));
        // TarPos.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
        TarPos   = glm::normalize(TarPos);
    }
};