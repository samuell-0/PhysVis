#include "Shader/shader.h"
#include "Object/Object.h"
#include <iostream>
#include <glad/glad.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_opengl.h>
#include <stdbool.h>
// #define STB_IMAGE_IMPLEMENTATION
// #include "Loader/stb_image.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "Setup/setup.hpp"
float vertices[] = {
    // first triangle
   -0.5f, -0.5f, 0.0f, 1, 0, 0, 1.0f, 1.0f,
    0.5f, -0.5f, 0.0f, 1, 0, 1, .0f, 1.0f,
    0.5f,  0.5f, 0.0f, 0, 1, 0, .0f, .0f,
   // second triangle
   -0.5f,  0.5f, 0.0f, 0, 0, 0, 1.0f, .0f,
    0.5f, -0.5f, 0.0f, 1, 0, 1, .0f, 1.0f,
    0.5f,  0.5f, 0.0f, 0, 1, 0, .0f, .0f,
    // 0.3f,  0.8f, 0.0f, 1, 1, 1,
};

float ivertices[] = {
    -0.8, 0.8, 0, 1, 0, 0,
    0, -0.8, 0, 0, 1, 0,
    0.8, 0.8, 0, 0, 0, 0,
};
float cubev[] = {
    -0.5f, -0.5f, -0.5f, 0.0f, 0.0f,
    0.5f, -0.5f, -0.5f, 1.0f, 0.0f,
    0.5f, 0.5f, -0.5f, 1.0f, 1.0f,
    0.5f, 0.5f, -0.5f, 1.0f, 1.0f,
    -0.5f, 0.5f, -0.5f, 0.0f, 1.0f,
    -0.5f, -0.5f, -0.5f, 0.0f, 0.0f,

    -0.5f, -0.5f, 0.5f, 0.0f, 0.0f,
    0.5f, -0.5f, 0.5f, 1.0f, 0.0f,
    0.5f, 0.5f, 0.5f, 1.0f, 1.0f,
    0.5f, 0.5f, 0.5f, 1.0f, 1.0f,
    -0.5f, 0.5f, 0.5f, 0.0f, 1.0f,
    -0.5f, -0.5f, 0.5f, 0.0f, 0.0f,

    -0.5f, 0.5f, 0.5f, 1.0f, 0.0f,
    -0.5f, 0.5f, -0.5f, 1.0f, 1.0f,
    -0.5f, -0.5f, -0.5f, 0.0f, 1.0f,
    -0.5f, -0.5f, -0.5f, 0.0f, 1.0f,
    -0.5f, -0.5f, 0.5f, 0.0f, 0.0f,
    -0.5f, 0.5f, 0.5f, 1.0f, 0.0f,

    0.5f, 0.5f, 0.5f, 1.0f, 0.0f,
    0.5f, 0.5f, -0.5f, 1.0f, 1.0f,
    0.5f, -0.5f, -0.5f, 0.0f, 1.0f,
    0.5f, -0.5f, -0.5f, 0.0f, 1.0f,
    0.5f, -0.5f, 0.5f, 0.0f, 0.0f,
    0.5f, 0.5f, 0.5f, 1.0f, 0.0f,

    -0.5f, -0.5f, -0.5f, 0.0f, 1.0f,
    0.5f, -0.5f, -0.5f, 1.0f, 1.0f,
    0.5f, -0.5f, 0.5f, 1.0f, 0.0f,
    0.5f, -0.5f, 0.5f, 1.0f, 0.0f,
    -0.5f, -0.5f, 0.5f, 0.0f, 0.0f,
    -0.5f, -0.5f, -0.5f, 0.0f, 1.0f,

    -0.5f, 0.5f, -0.5f, 0.0f, 1.0f,
    0.5f, 0.5f, -0.5f, 1.0f, 1.0f,
    0.5f, 0.5f, 0.5f, 1.0f, 0.0f,
    0.5f, 0.5f, 0.5f, 1.0f, 0.0f,
    -0.5f, 0.5f, 0.5f, 0.0f, 0.0f,
    -0.5f, 0.5f, -0.5f, 0.0f, 1.0f
};
int indices[] = {
    1, 2, 3,
    0, 3, 1,
    2, 3, 4,
};

glm::mat4 Model = glm::mat4(1);
glm::mat4 LookAt = glm::mat4(1);
glm::mat4 Perspective = glm::mat4(1);
glm::mat4 transform = glm::mat4(1);

glm::vec3 CamPos = glm::vec3(0, 0, 6);
glm::vec3 TarPos = glm::vec3(0, 0, -1);
glm::vec3 Up = glm::vec3(0, 1, 0);

float CamSpeed = 0.4f; // Speed of the camera movement

float pitch = 0.0f; // Pitch angle for the camera
float yaw = 0.0f; // Yaw angle for the camera

float xoffset = 0.0f; // Offset for the camera position
float yoffset = 0.0f; // Offset for the camera position

float sensetivity = 0.07f; // Adjust sensitivity as needed
bool firstMouse = true;

void reset(){
    Model = glm::mat4(1);
    LookAt = glm::mat4(1);
    Perspective = glm::mat4(1);
    transform = glm::mat4(1);
}
int main()
{
    Windowsdl win(1280, 720);
    SDL_WarpMouseInWindow(win.getwindow(), 1280 / 2, 720 / 2);
    SDL_SetRelativeMouseMode(SDL_TRUE); // Enable infinite mouse movement for fly camera
    firstMouse = true; // Reset on startup or after enabling relative mode

    Texture tex1("sam.jpg");
    tex1.BindTex(0);

    // it appears I can not use the same variable for two textures
    // Texture tex2("sam1.jpg"); 
    // tex2.BindTex(1);


    Shader shaderprogram("/home/saros/Cpp/GLSL/shader_one/vert.glsl", "/home/saros/Cpp/GLSL/shader_one/frag.glsl");
    shaderprogram.check_success();    
    shaderprogram.use();

    shaderprogram.setint("utex", 0);
    shaderprogram.setint("utex1", 0);

    // glm::mat4 transform = glm::mat4(1.0f);
    // shaderprogram.setmat4("transform", transform);

    Object Tri(cubev, indices, 5, 36, 0);
    Tri.Pointer(3, GL_FLOAT);
    //Tri.Pointer(3, GL_FLOAT);
    Tri.Pointer(2, GL_FLOAT);

    // Object invTri(ivertices, 6, 3);
    // invTri.Pointer(3, GL_FLOAT);
    // invTri.Pointer(3, GL_FLOAT);

    bool quit = false;
    SDL_Event e;
    glClearColor(0.2, 0.2, 0.2, 1.0);
    float time;
    glm::vec3 cubepos[] = { 
        glm::vec3(-1.0f, 0.0f, -10.0f),
        glm::vec3(1.0f, 1.0f, -7.0f),
        glm::vec3(-2.0f, 0.0f, -6.0f),
        glm::vec3(1.0f, 0.0f, -9.0f),
        glm::vec3(0.0f, -1.0f, -6.0f)
    };
    // glm::mat4 transform = glm::mat4(1.0f);
    while (!quit) {
        while (SDL_PollEvent(&e) != 0) {
            switch (e.type) {
                case SDL_QUIT: quit =  true; break;
                case SDL_MOUSEMOTION:
                    // Ignore first event and any with no movement
                    if (firstMouse || (e.motion.xrel == 0 && e.motion.yrel == 0)) {
                        std::cout << "firstMouse: " << firstMouse << std::endl;
                        firstMouse = false;
                        break;
                    }
                    yoffset = e.motion.yrel; // Get the relative motion in the Y direction
                    xoffset = e.motion.xrel; // Get the relative motion in the X direction

                    pitch -= yoffset * sensetivity;
                    yaw   -= xoffset * sensetivity;
                    // Update camera direction based on pitch and yaw
                    TarPos.z = -cos(glm::radians(yaw)) * cos(glm::radians(pitch));
                    TarPos.y = -sin(glm::radians(pitch));
                    TarPos.x = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
                    std::cout << "0.9995630.003665180.0293171" << TarPos.x << TarPos.y << TarPos.z << std::endl;
                    TarPos = glm::normalize(TarPos);
                    break;
                case SDL_KEYDOWN:
                    switch (e.key.keysym.sym) {
                        case SDLK_ESCAPE:
                            quit = true;
                            break;
                        case SDLK_q:
                            quit =  true;
                        case SDLK_w:
                            CamPos = CamPos + CamSpeed * Up;
                            break;
                        case SDLK_s:
                            CamPos = CamPos - CamSpeed * Up;
                            break;
                        case SDLK_a:
                            CamPos = CamPos + CamSpeed * glm::cross(Up, TarPos);
                            break;
                        case SDLK_d:
                            CamPos = CamPos - CamSpeed * glm::cross(Up, TarPos);
                            break;
                        case SDLK_DOWN:
                            CamPos = CamPos - CamSpeed * TarPos;
                            break;
                        case SDLK_UP:
                            CamPos = CamPos + CamSpeed * TarPos;
                            break;
                        default:
                            break;
                    }
            }
        }
        time = (float)SDL_GetTicks()/1000;
        glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
        for(unsigned int i = 0; i < 5; i++)
        {
            reset();
            // model matrix: from local coordinate to the world coordinate
            Model = glm::translate(Model, cubepos[i]);
            Model = glm::rotate(Model, time, glm::vec3(1.0f, 0, 0));
            Model = glm::rotate(Model, time, glm::vec3(0, 0, 1.0f));
            // view matrix: assuming there is a camera at CamPos(CamPos = the origin at first),
            //  it chenges the world space to this camera space
            LookAt = glm::lookAt(CamPos, CamPos + TarPos, Up);
            // applies perspective to this camera space
            Perspective = glm::perspective(glm::radians(45.0f), 1280.0f / 720.0f, 0.1f, 1000.0f);

            transform = Perspective * LookAt * Model;

            shaderprogram.setmat4("transform", transform);
            
            Tri.ArrDraw();
        }
        win.Swap();
    }
    win.Done();
}
