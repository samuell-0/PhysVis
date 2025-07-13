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

// -----------------------------------------------------------------------------
// SDL + OpenGL + ImGui window wrapper
// -----------------------------------------------------------------------------
class WindowSDL {
private:
    SDL_Window*   window{};
    SDL_GLContext context{};
    int width{}, height{};
    bool MouseCaptured = false;
    bool Dragging = false;
    Camera* camera = nullptr;
    float mouse_x;
    float mouse_y;

public:
    WindowSDL() {
        // if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        //     SDL_Log("SDL_Init Error: %s", SDL_GetError());
        //     std::exit(-1);
        // }
        if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD))
        {
            printf("Error: SDL_Init(): %s\n", SDL_GetError());
            std::exit(-1);
        }

        SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
        SDL_GL_SetAttribute(SDL_GL_MULTISAMPLEBUFFERS, 1);
        SDL_GL_SetAttribute(SDL_GL_MULTISAMPLESAMPLES, 4);


        window = SDL_CreateWindow("SDL OpenGL", 1000, 700, SDL_WINDOW_OPENGL | SDL_WINDOW_FULLSCREEN);
        if (!window) {
            SDL_Log("SDL_CreateWindow Error: %s", SDL_GetError());
            std::exit(-1);
        }

        context = SDL_GL_CreateContext(window);
        SDL_GL_MakeCurrent(window, context);
        SDL_GL_SetSwapInterval(1); // Enable VSync

        if (!gladLoadGLLoader((GLADloadproc)SDL_GL_GetProcAddress)) {
            std::cerr << "Failed to initialize GLAD" << std::endl;
            std::exit(-1);
        }

        // Initial viewport & dimensions
        SDL_GetWindowSize(window, &width, &height);
        glViewport(0, 0, width, height);

        IMGUI_CHECKVERSION();
        ImGui::CreateContext();
        auto& io = ImGui::GetIO(); (void)io;
        // io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
        io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;
        ImGui::StyleColorsDark();

        ImGui_ImplSDL3_InitForOpenGL(window, context);
        ImGui_ImplOpenGL3_Init("#version 330 core");

        glEnable(GL_MULTISAMPLE);
        glEnable(GL_DEPTH_TEST);
        SDL_ShowWindow(window);
    }

    ~WindowSDL() {
        ImGui_ImplOpenGL3_Shutdown();
        ImGui_ImplSDL3_Shutdown();
        ImGui::DestroyContext();
        if (context) SDL_GL_DestroyContext(context);
        if (window) SDL_DestroyWindow(window);
        SDL_Quit();
    }

    bool GetMouseState() const {
        return MouseCaptured;
    }

    bool GetDoubleState() const {
        return Dragging;
    }

    void SetCamera(Camera* cam) {
        camera = cam;
    }

    // Poll and dispatch events
    void PollEvents(bool& quit) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            ImGui_ImplSDL3_ProcessEvent(&event);
            // if (event.type == SDL_EVENT_WINDOW_RESIZED) {
            //     SDL_GetWindowSize(window, &width, &height);
            //     glViewport(0, 0, width, height);
            // }

            //if "m" is touched mouse capture is toggled
            if (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_M) {
                MouseCaptured = !MouseCaptured;
                if (MouseCaptured) {
                    SDL_SetWindowRelativeMouseMode(this->GetNativeWindow(), true);
                }
                else {
                    SDL_SetWindowRelativeMouseMode(this->GetNativeWindow(), false);
                }
            }
            
            if (event.type == SDL_EVENT_MOUSE_MOTION) {
                if (!MouseCaptured) {
                    mouse_x = event.motion.x;
                    mouse_y = event.motion.y;
                }
                else if (camera) {
                    camera->ProcessEvent(event, quit);
                }
            }

            // if (MouseCaptured && userEventHandler) userEventHandler(event, quit);
        }
    }

    void SwapBuffers() {
        SDL_GL_SwapWindow(window);
    }

    WindowSDL* GetWinowPointer() {
        return this;
    }

    SDL_Window* GetNativeWindow() const { return window; }
    int GetWidth() const  { return width; }
    int GetHeight() const { return height; }

    // Hook for user to handle events not consumed by ImGui
    std::function<void(const SDL_Event&, bool&)> userEventHandler;
};

// Usage example:
//
// WindowSDL win;
// Camera camera({0,0,3}, {0,0,-1}, {0,1,0});
// bool quit = false;
// Uint64 last = SDL_GetTicks();
//
// win.userEventHandler = [&](const SDL_Event& e, bool& q){ camera.ProcessEvent(e,q); };
//
// while (!quit) {
//     win.PollEvents(quit);
//     Uint64 now = SDL_GetTicks();
//     float delta = (now - last) / 1000.0f;
//     last = now;
//
//     const bool* keys = SDL_GetKeyboardState(nullptr);
//     camera.UpdateMovement(keys, delta);
//
//     // render here using camera.GetTransform()
//     win.SwapBuffers();
// }
