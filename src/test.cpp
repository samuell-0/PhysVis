#include "Shader/shader.h"
#include "Object/Object.h"
#include <iostream>
#include <glad/glad.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_opengl.h>
#include <stdbool.h>
#define STB_IMAGE_IMPLEMENTATION
#include "Loader/stb_image.h"

float vertices[] = {
    // first triangle
   -0.5f, -0.5f, 0.0f, 1, 0, 0, 1.0f, 1.0f,
    0.5f, -0.5f, 0.0f, 1, 0, 1, .0f, 1.0f,
    0.5f,  0.5f, 0.0f, 0, 1, 0, .0f, .0f,
   // second triangle
   -0.5f,  0.5f, 0.0f, 0, 0, 0, 1.0f, .0f,
//    -0.5f, -0.5f, 0.0f, 1, 0, 0,
//     0.5f,  0.5f, 0.0f, 0, 1, 0,
    // 0.3f,  0.8f, 0.0f, 1, 1, 1,
};

float ivertices[] = {
    -0.8, 0.8, 0, 1, 0, 0,
    0, -0.8, 0, 0, 1, 0,
    0.8, 0.8, 0, 0, 0, 0,
};

int indices[] = {
    1, 2, 3,
    0, 3, 1,
    2, 3, 4,
};

int width, height, nrChannels;
unsigned char *data = stbi_load("sam.jpg", &width, &height, &nrChannels, 0);
unsigned int tex;
unsigned char *data1 = stbi_load("sam1.jpg", &width, &height, &nrChannels, 0);
unsigned int tex1;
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

    //glEnable(GL_MULTISAMPLE);

    glGenTextures(1, &tex);
    glBindTexture(GL_TEXTURE_2D, tex);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
    glGenerateMipmap(GL_TEXTURE_2D);
    stbi_image_free(data);

    glGenTextures(1, &tex1);
    glBindTexture(GL_TEXTURE_2D, tex1);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data1);
    glGenerateMipmap(GL_TEXTURE_2D);
    stbi_image_free(data1);

    Shader shaderprogram("/home/saros/Cpp/GLSL/shader_two/vert.glsl", "/home/saros/Cpp/GLSL/shader_two/frag.glsl");
    shaderprogram.check_success();    
    shaderprogram.use();
    shaderprogram.setint("utex", 0);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, tex);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, tex1);

    Object Tri(vertices, indices, 8, 4, 2);
    Tri.Pointer(3, GL_FLOAT);
    Tri.Pointer(3, GL_FLOAT);
    Tri.Pointer(2, GL_FLOAT);

    // Object invTri(ivertices, 6, 3);
    // invTri.Pointer(3, GL_FLOAT);
    // invTri.Pointer(3, GL_FLOAT);

    bool quit = false;
    SDL_Event e;
    glClearColor(0, 0.3, 0.3, 1.0);
    float time = SDL_GetTicks();
    int i = 0;
    while (!quit) {
        while (SDL_PollEvent(&e) != 0) {
            switch (e.type) {
                case SDL_QUIT: quit =  true; break;
            }
        }
        i++;
        time = SDL_GetTicks();
        glClear(GL_COLOR_BUFFER_BIT);
        // glDrawArrays(GL_TRIANGLES, 0, 3);
        // invTri.ArrDraw(3);
        //Tri.ArrDraw(6);
        Tri.ElemDraw();
        SDL_GL_SwapWindow(window);
    }
    SDL_GL_DeleteContext(context);
    
    SDL_DestroyWindow(window);
    SDL_Quit();
}
