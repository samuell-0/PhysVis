#pragma once

#include "Shader/shader.h"
#include "Object/Object.h"
#include <iostream>
#include <glad/glad.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_opengl.h>
#include <stdbool.h>
#define STB_IMAGE_IMPLEMENTATION
#include "Loader/stb_image.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

class Texture{
    private:
        int width, height, nrChannels;
        unsigned char *data;
        unsigned int tex;

    public:
        Texture(const char* path){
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
        void BindTex(int to){
            glActiveTexture(GL_TEXTURE0 + to);
            glBindTexture(GL_TEXTURE_2D, tex);
        }
};

class Windowsdl{
    private:
        SDL_GLContext context;
        SDL_Window *window;

    public:
        Windowsdl(int x, int y){
            SDL_InitSubSystem(SDL_INIT_VIDEO);
            SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
            SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
            SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
            SDL_GL_SetAttribute(SDL_GL_MULTISAMPLEBUFFERS, 1);// 1 to enable and 0 for disabling
            SDL_GL_SetAttribute(SDL_GL_MULTISAMPLESAMPLES, 4);

            window = SDL_CreateWindow("SDL OpenGL", -1, -1, 1280, 720, SDL_WINDOW_OPENGL|SDL_WINDOW_RESIZABLE);

            context = SDL_GL_CreateContext(window);
            SDL_GL_MakeCurrent(window, context);

            gladLoadGLLoader((GLADloadproc)SDL_GL_GetProcAddress);
            if (!gladLoadGLLoader((GLADloadproc)SDL_GL_GetProcAddress)) {
                std::cerr << "Failed to initialize GLAD" << std::endl;
            }

            glEnable(GL_MULTISAMPLE);
            glEnable(GL_DEPTH_TEST);
        }

        void Swap(){
            SDL_GL_SwapWindow(window);
        }

        SDL_Window* getwindow(){
            return window;
        }

        void Done(){
            SDL_GL_DeleteContext(context);

            SDL_DestroyWindow(window);
            SDL_Quit();
        }
    
};