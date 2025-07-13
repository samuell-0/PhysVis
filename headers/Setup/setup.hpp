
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

class Camera {
private:
    float CamSpeed = 2.5f;
    float pitch = 0.0f;
    float yaw = 0.0f;
    float sensetivity = 0.01f;
    float fov = 45.0f;
    float aspect;
    glm::vec3 CamPos;
    glm::vec3 TarPos;
    glm::vec3 Up;
public:
    Camera(glm::vec3 CamPos, glm::vec3 TarPos, glm::vec3 Up) : CamPos(CamPos), TarPos(TarPos), Up(Up) {
        SDL_Rect display_bounds;
        if (SDL_GetDisplayBounds(0, &display_bounds) != 0) {
            SDL_Log("SDL_GetDisplayBounds Error: %s", SDL_GetError());
        }
        aspect = static_cast<float>(display_bounds.w) / static_cast<float>(display_bounds.h);
    }
    void Update(bool &quit, float delta) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            switch (event.type) {
            case SDL_EVENT_QUIT:
                quit = true;
                break;
            case SDL_EVENT_MOUSE_WHEEL:
                fov -= event.wheel.y;
                if (fov < 1.0f) fov = 1.0f;
                if (fov > 45.0f) fov = 45.0f;
                break;
            case SDL_EVENT_MOUSE_MOTION:
                pitch -= event.motion.yrel * sensetivity;
                yaw -= event.motion.xrel * sensetivity;
                if (pitch > 89.0f) pitch = 89.0f;
                if (pitch < -89.0f) pitch = -89.0f;
                if (yaw < 0.0f) yaw += 360.0f;
                TarPos.z = -cos(glm::radians(yaw)) * cos(glm::radians(pitch));
                TarPos.y = -sin(glm::radians(pitch));
                TarPos.x = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
                TarPos = glm::normalize(TarPos);
                break;
            case SDL_EVENT_KEY_DOWN:
                switch (event.key.key) {
                    case SDLK_ESCAPE:
                        quit = true;
                        break;
                    case SDLK_Q:
                        quit = true;
                        break;
                    case SDLK_W:
                        CamPos = CamPos + CamSpeed * delta * Up;
                        break;
                    case SDLK_S:
                        CamPos = CamPos - CamSpeed * delta * Up;
                        break;
                    case SDLK_A:
                        CamPos = CamPos + CamSpeed * delta * glm::cross(Up, TarPos);
                        break;
                    case SDLK_D:
                        CamPos = CamPos - CamSpeed * delta * glm::cross(Up, TarPos);
                        break;
                    case SDLK_LEFT:
                        CamPos = CamPos + CamSpeed * delta * glm::cross(Up, TarPos);
                        break;
                    case SDLK_RIGHT:
                        CamPos = CamPos - CamSpeed * delta * glm::cross(Up, TarPos);
                        break;
                    case SDLK_DOWN:
                        CamPos = CamPos - CamSpeed * delta * TarPos;
                        break;
                    case SDLK_UP:
                        CamPos = CamPos + CamSpeed * delta * TarPos;
                        break;
                    default:
                        break;
                }
            }
        }
    }
    glm::mat4 GetTransform() {
        // view matrix: assuming there is a camera at CamPos(CamPos = the origin at first),
        //  it chenges the world space to this camera space
        // then:
        // applies perspective to this camera space
        return glm::perspective(glm::radians(fov), 1280.0f / 720.0f, 0.1f, 1000.0f) * glm::lookAt(CamPos, CamPos + TarPos, Up);
    }
};


class Texture {
private:
    int width, height, nrChannels;
    unsigned int tex;
public:
    Texture(const char *path) {
        unsigned char *data = stbi_load(path, &width, &height, &nrChannels, 0);
        glGenTextures(1, &tex);
        glBindTexture(GL_TEXTURE_2D, tex);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
        stbi_image_free(data);
    }
    void BindTex(int to) {
        glActiveTexture(GL_TEXTURE0 + to);
        glBindTexture(GL_TEXTURE_2D, tex);
    }
};


class Windowsdl {
private:
    SDL_GLContext context;
    SDL_Window *window;
    int width, height;
    SDL_Rect display_bounds;
public:
    Windowsdl(int x, int y) {
        SDL_Init(SDL_INIT_VIDEO);
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
        SDL_GL_SetAttribute(SDL_GL_MULTISAMPLEBUFFERS, 1);
        SDL_GL_SetAttribute(SDL_GL_MULTISAMPLESAMPLES, 4);
        window = SDL_CreateWindow("SDL OpenGL", 1280, 720, SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE | SDL_WINDOW_FULLSCREEN);
        context = SDL_GL_CreateContext(window);
        SDL_GL_MakeCurrent(window, context);
        gladLoadGLLoader((GLADloadproc)SDL_GL_GetProcAddress);

        if (SDL_GetDisplayBounds(0, &display_bounds) != 0) {
            SDL_Log("SDL_GetDisplayBounds Error: %s", SDL_GetError());
        }

        IMGUI_CHECKVERSION();
        ImGui::CreateContext();
        ImGuiIO& io = ImGui::GetIO(); (void)io;
        io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;     // Enable Keyboard Controls
        io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;   
        ImGui::StyleColorsDark();
        ImGui_ImplSDL3_InitForOpenGL(window, context);
        ImGui_ImplOpenGL3_Init("#version 460");

        glEnable(GL_MULTISAMPLE);
        glEnable(GL_DEPTH_TEST);
    }
    //Get Height
    int getHeight() {
        return display_bounds.h;
    }
    //Get Width
    int getWidth() {
        return display_bounds.w;
    }
    void Swap() {
        SDL_GL_SwapWindow(window);
    }
    SDL_Window *getwindow() {
        return window;
    }
    void Done() {
        ImGui_ImplOpenGL3_Shutdown();
        ImGui_ImplSDL3_Shutdown();
        ImGui::DestroyContext();
        SDL_GL_DestroyContext(context);
        SDL_DestroyWindow(window);
        SDL_Quit();
    }
};