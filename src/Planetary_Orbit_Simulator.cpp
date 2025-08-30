#include "Shader/Shader.h"
#include "Objects/CubeRobot.h"
#include "Mesh/Mesh.h"
#include <glad/glad.h>
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "Window/Window.h"
#include "Camera/Camera.h"
#include <fstream>
#include "Texture/Texture.hpp"
#include "FileSystem/FileSystem.h"
#include <thread>
#include <unistd.h>
#include <semaphore>
#include <mutex>
#include <sys/inotify.h>
#include <sys/eventfd.h>
#include <poll.h>
#include <atomic>
float vertices[] = {
    -0.5f, -0.5f, -0.5f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f,
     0.5f, -0.5f, -0.5f, 0.0f, 0.0f, -1.0f, 1.0f, 0.0f,
     0.5f,  0.5f, -0.5f, 0.0f, 0.0f, -1.0f, 1.0f, 1.0f,
     0.5f,  0.5f, -0.5f, 0.0f, 0.0f, -1.0f, 1.0f, 1.0f,
    -0.5f,  0.5f, -0.5f, 0.0f, 0.0f, -1.0f, 0.0f, 1.0f,
    -0.5f, -0.5f, -0.5f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f,

    -0.5f, -0.5f, 0.5f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
     0.5f, -0.5f, 0.5f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f,
     0.5f,  0.5f, 0.5f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f,
     0.5f,  0.5f, 0.5f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f,
    -0.5f,  0.5f, 0.5f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f,
    -0.5f, -0.5f, 0.5f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,

    -0.5f,  0.5f,  0.5f, -1.0f, 0.0f, 0.0f, 1.0f, 0.0f,
    -0.5f,  0.5f, -0.5f, -1.0f, 0.0f, 0.0f, 1.0f, 1.0f,
    -0.5f, -0.5f, -0.5f, -1.0f, 0.0f, 0.0f, 0.0f, 1.0f,
    -0.5f, -0.5f, -0.5f, -1.0f, 0.0f, 0.0f, 0.0f, 1.0f,
    -0.5f, -0.5f,  0.5f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    -0.5f,  0.5f,  0.5f, -1.0f, 0.0f, 0.0f, 1.0f, 0.0f,

     0.5f,  0.5f,  0.5f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f,
     0.5f,  0.5f, -0.5f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f,
     0.5f, -0.5f, -0.5f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f,
     0.5f, -0.5f, -0.5f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f,
     0.5f, -0.5f,  0.5f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f,
     0.5f,  0.5f,  0.5f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f,

    -0.5f, -0.5f, -0.5f, 0.0f, -1.0f, 0.0f, 0.0f, 1.0f,
     0.5f, -0.5f, -0.5f, 0.0f, -1.0f, 0.0f, 1.0f, 1.0f,
     0.5f, -0.5f,  0.5f, 0.0f, -1.0f, 0.0f, 1.0f, 0.0f,
     0.5f, -0.5f,  0.5f, 0.0f, -1.0f, 0.0f, 1.0f, 0.0f,
    -0.5f, -0.5f,  0.5f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f,
    -0.5f, -0.5f, -0.5f, 0.0f, -1.0f, 0.0f, 0.0f, 1.0f,

    -0.5f, 0.5f, -0.5f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
     0.5f, 0.5f, -0.5f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f,
     0.5f, 0.5f,  0.5f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f,
     0.5f, 0.5f,  0.5f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f,
    -0.5f, 0.5f,  0.5f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f,
    -0.5f, 0.5f, -0.5f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f
};
int signal_to_exit = eventfd(0, EFD_NONBLOCK);// Atomically handeled
int signal_to_render = eventfd(1, 0);// Blocking
int signal_to_update = eventfd(0, 0);// Blocking
int main() {

    WindowSDL window = WindowSDL(false);
    
    // Mesh* cube = new(Mesh::meshFreelist.GetMem()) Mesh("cube", vertices, 288, 8);
    // cube->Pointer(3);
    // cube->Pointer(3);
    // cube->Pointer(2);
    Mesh* mesh = LoadMesh_obj("monkey", "/home/saros/Cpp/Model/beetle.obj");
    mesh->Pointer(3);
    mesh->Pointer(3);
    SceneNode* Cube = new(SceneNode::nodeFreelist.GetMem()) SceneNode("cube", nullptr);
    Cube->Scale(0.02);
    SceneNode::root = Cube;
    Camera* camera = new Camera(&window);

    Shader* defaultShader = new(Shader::shaderFreelist.GetMem()) Shader("Default Shader", "/home/saros/Cpp/GLSL/Lighting/Lvert.glsl", "/home/saros/Cpp/GLSL/Lighting/Lfrag.glsl");
    bool quit = false;
    auto update = [&](){// Does the work/updtae/physics regardless of wether the rendering thread is ready to swap, then swaps when it's ready
        uint64_t i;
        while(!quit){
            SceneNode::root->Update();
            read(signal_to_update, &i, sizeof(uint64_t));// Blocking; should wait for a signal from the rendering thread
            std::swap(SceneNode::backBuffer, SceneNode::frontBuffer);
            i = 1;
            write(signal_to_render, &i, sizeof(uint64_t));
            i = 0;
        }
    };
    auto watch = [&](){
        uint64_t i;
        char buf[sizeof(inotify_event)];
        struct pollfd fds[2] = {
            { inotifyFileDescriptor, POLLIN, 0 },
            { signal_to_exit, POLLIN, 0 }
        };
        while (!quit){
            int pollNum = poll(fds, 2, -1);
            // TOLOG
            if (fds[0].revents & POLLIN) {// There is a change in one of the watched files
                read(inotifyFileDescriptor, buf, sizeof(inotify_event));// NOTE: We might also make this non blocking....idk study it man
                // TOLOG
                if (Shader::autoReload) {
                    shader_read_signal.store(true);
                }
            }
            if (fds[1].revents & POLLIN) {
                read(signal_to_exit, &i, sizeof(uint64_t));// on the next iteration of the outer while loop, it will exit
                // TOLOG maybe
            }
        }
    };
    std::thread updateThread(update);
    std::thread watchShaders(watch);
    
    uint64_t i;
    while (!quit){
        if (shader_read_signal){// Implict load
            shader_read_signal.store(false);
            ((Shader*)Shader::shaderFreelist[Shader::inUse])->Reload();
        }
        
        read(signal_to_render, &i, sizeof(uint64_t));// A blocking read; waits for the update thread to finish its work and swap the pointers
        window.PollEvents(&quit);
        ((Shader*)Shader::shaderFreelist[Shader::inUse])->setmat4("transform", Camera::cameras[Camera::inUse]->GetTransform());
        ((Shader*)Shader::shaderFreelist[Shader::inUse])->setfloatv3("CamPos", Camera::cameras[Camera::inUse]->CamPos);
        window.Render();
        i = 1;
        write(signal_to_update, &i, sizeof(uint64_t));
        i = 0;
    }
    uint64_t ext = 1;
    write(signal_to_exit, &ext, sizeof(uint64_t));
    watchShaders.join();
    updateThread.join();
    return 0;
}