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
    Object* SelectedObject = nullptr;
    Camera* camera = nullptr;
    float mouse_x;
    float mouse_y;
    Object** objects = nullptr; // Pointer to array of Object pointers
    int objectCount = 0;        // Number of objects
    Shader* pickerShader; // Shader for picking objects
public:
    WindowSDL();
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

    // Object management
    void AddObject(Object* obj);
    void RemoveObject(Object* obj);
    Object* GetObject(int index) const;
    int GetObjectCount() const;

};