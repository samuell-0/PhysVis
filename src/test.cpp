#include "Shader/shader.h"
#include "Object/Object.h"
#include <iostream>
#include <glad/glad.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_opengl.h>
#include <stdbool.h>

float vertices[] = {
    -0.5f, -0.5f, -0.5f, 1, 0, 0,
    0.5f, -0.5f, .5f, 0, 1, 0,
    .0f, 0.5f, .0f, 0, 0, 1,
};

float ivertices[] = {
    -0.8, 0.8, 0, 1, 0, 0,
    0, -0.8, 0, 0, 1, 0,
    0.8, 0.8, 0, 0, 0, 0,
};

float sam[] = {
    0, -0.8, 0, 0, 1, 0,
    0.8, 0.8, 0, 0, 0, 0,  
    -0.5f, -0.5f, -0.5f, 1, 0, 0,
    0.5f, -0.5f, .5f, 0, 1, 0,
    .0f, 0.5f, .0f, 0, 0, 1,
    -0.8, 0.8, 0, 1, 0, 0,

};

int main()
{
    SDL_InitSubSystem(SDL_INIT_VIDEO);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_MULTISAMPLEBUFFERS, 1);// 1 to enable and 0 for disabling
    SDL_GL_SetAttribute(SDL_GL_MULTISAMPLESAMPLES, 4);
    SDL_Window *window = SDL_CreateWindow("SDL OpenGL", -1, -1, 1280, 720, SDL_WINDOW_OPENGL|SDL_WINDOW_RESIZABLE);
    SDL_GLContext context = SDL_GL_CreateContext(window);
    SDL_GL_MakeCurrent(window, context);
    gladLoadGLLoader((GLADloadproc)SDL_GL_GetProcAddress);
    if (!gladLoadGLLoader((GLADloadproc)SDL_GL_GetProcAddress)) {
        std::cerr << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    glEnable(GL_MULTISAMPLE);

    Shader shaderprogram("/home/saros/Cpp/GLSL/shader_two/vert.glsl", "/home/saros/Cpp/GLSL/shader_two/frag.glsl");
    shaderprogram.check_success();    
    shaderprogram.use();

    Object Sam(sam, 6, 6);
    // Object Tri(vertices, 6, 3);
    // Tri.Pointer(3, GL_FLOAT);
    // Tri.Pointer(3, GL_FLOAT);

    // Object invTri(ivertices, 6, 3);
    // invTri.Pointer(3, GL_FLOAT);
    // invTri.Pointer(3, GL_FLOAT);

    bool quit = false;
    SDL_Event e;
    glClearColor(0, 0.3, 0.3, 1.0);
    float time = SDL_GetTicks();

    while (!quit) {
        while (SDL_PollEvent(&e) != 0) {
            switch (e.type) {
                case SDL_QUIT: quit =  true; break;
            }
        }
        time = SDL_GetTicks();
        glClear(GL_COLOR_BUFFER_BIT);
        //glDrawArrays(GL_TRIANGLES, 0, 3);
        // invTri.ArrDraw(3);
        // Tri.ArrDraw(3);
        Sam.ArrDraw(6);
        SDL_GL_SwapWindow(window);
    }
    SDL_GL_DeleteContext(context);
    
    SDL_DestroyWindow(window);
    SDL_Quit();
}
