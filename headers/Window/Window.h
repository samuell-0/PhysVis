#pragma once

#include <glad/glad.h>
#include <SDL3/SDL.h>
#include "imgui.h"
#include "imgui_impl_sdl3.h"
#include "imgui_impl_opengl3.h"
#include <iostream>
#include <functional>
#include "Camera/Camera.h"
#include "Object/Object.h"
#include "Shader/Shader.h"
class Camera;
class WindowSDL {
private:
    unsigned int pickingFBO;
    unsigned int pickingTexture;
    unsigned int depthRBO;
    SDL_Window*   window{};
    SDL_GLContext context{};
    int width{}, height{};
    bool MouseCaptured = false;
    bool Dragging = false;
    glm::vec3 backGroundColor = glm::vec3(0, 0, 0);
    Object* SelectedObject = nullptr;
    Camera* camera = nullptr;
    float mouse_x;
    float mouse_y;

    Shader* pickerShader; // Shader for picking objects
public:
    WindowSDL(bool full_screen = true);
    void PollEvents(bool& quit);
    void RenderFrameBuffer() const;
    Object* ExtractObject(float x, float y) const;
    void SetCamera(Camera* cam);
    void SwapBuffers();
    WindowSDL* GetWinowPointer();
    Camera* GetCamera() const;
    bool GetMouseState() const;
    bool GetDragState() const;
    SDL_Window* GetNativeWindow() const;
    float GetWidth() const;
    float GetHeight() const;

    void Close();

    // std::function<void(const SDL_Event&, bool&)> userEventHandler;

};