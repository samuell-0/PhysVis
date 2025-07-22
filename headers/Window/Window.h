#pragma once

#include <glad/glad.h>
#include <SDL3/SDL.h>
#include "Camera/Camera.h"
#include "Mesh/Mesh.h"
#include "Shader/Shader.h"
#include "imgui.h"
#include "imgui_impl_sdl3.h"
#include "imgui_impl_opengl3.h"
#include <iostream>
#define RATIO 0.2
class Camera;
class WindowSDL {
private:
    unsigned int pickingFBO;
    unsigned int pickingTexture;
    unsigned int depthRBO;
    SDL_Window*   window{};
    SDL_GLContext context{};
    int width{}, height{};

    glm::vec3 backGroundColor = glm::vec3(0, 0, 0);
    Mesh* SelectedMesh = nullptr;
    Camera* camera = nullptr;
    float mouse_x;
    float mouse_y;

public:
    bool MouseCaptured = false;
    bool Dragging = false;

    WindowSDL(bool full_screen = true);
    void PollEvents(bool& quit);
    // void RenderFrameBuffer() const;
    // Mesh* ExtractMesh(float x, float y) const;
    void SetCamera(Camera* cam){camera = cam;}
    void SwapBuffers(){ SDL_GL_SwapWindow(window); }
    WindowSDL* GetWinowPointer() {return this;}
    SDL_Window* GetNativeWindow() const { return window; }

    float GetWidth() const{ return width; }

    float GetHeight()const{ return height; }

    void IInit() const;
    void IRender() const;
    void ISceneInfo() const;
    void ICameraOptions();
    void INodeOptions();
    void IOpenglOptions() const;
    void IColorOptions();
    void ISimulationOptions();
    void IGraph();
    void PopNodeOptions() const;
    void ITest();
    void Close();

    // std::function<void(const SDL_Event&, bool&)> userEventHandler;

};