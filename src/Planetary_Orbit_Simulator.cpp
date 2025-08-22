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
int ext = eventfd(0, EFD_NONBLOCK);// Atomically handeled

int main() {

    WindowSDL window = WindowSDL(false);
    
    Mesh* cube = new Mesh("cube", vertices, 8, 36);
    cube->Pointer(3);
    cube->Pointer(3);
    cube->Pointer(2);

    SceneNode* Cube = new SceneNode("cube", cube);
    Cube->Scale(0.2);
    SceneNode::root = Cube;
    Camera* camera = new Camera(window);

    Shader* defaultShader = new Shader("Default Shader", "/home/saros/Cpp/GLSL/Lighting/Lvert.glsl", "/home/saros/Cpp/GLSL/Lighting/Lfrag.glsl");
    bool quit = false;
    std::binary_semaphore signal_to_update{1};
    std::binary_semaphore signal_to_render{0};
    auto update = [&](){// does the work/updtae/physics regardless of wether the rendering thread is ready to swap, then swaps when it's ready
        while(!quit){
            SceneNode::root->Update();
            signal_to_update.acquire();
            std::swap(SceneNode::updateBuffer, SceneNode::renderBuffer);
            signal_to_render.release();
        }
    };
    auto watch = [&](){
        struct pollfd fds[2] = {
            { inotifyFileDescriptor, POLLIN, 0 },
            { ext, POLLIN, 0 }
        };
        while (!quit){
            int pollNum = poll(fds, 2, -1);
            if (pollNum == -1) {
                // TOLOG
                if (errno == EINTR) continue;
                perror("poll");
                break;
            }
            if (fds[0].revents & POLLIN) {
                char buf[sizeof(inotify_event)];
                ssize_t len = read(inotifyFileDescriptor, buf, sizeof(inotify_event));// NOTE: We might also make this non blocking....idk study it man
                if (len == -1 && errno != EAGAIN) {
                    // TOLOG
                    perror("read");
                    break;
                }
                if (Shader::autoReload) {
                    uint64_t one = 1;
                    write(eventFileDescriptor, &one, sizeof(uint64_t));
                }
            }
            if (fds[1].revents & POLLIN) {
                uint64_t u;
                read(ext, &u, sizeof(uint64_t));
                // TOLOG maybe
                // std::cout << "Received eventfd signal: " << u << std::endl;
            }
        }
    };
    std::thread updateThread(update);
    std::thread watchShaders(watch);
    uint64_t i;
    while (!quit){
        read(eventFileDescriptor, &i, sizeof(uint64_t));
        if (i > 0){
            Shader::shaders[Shader::inUse]->Reload();
            i = 0;
        }
        signal_to_render.acquire();
        window.PollEvents(&quit);
        Shader::shaders[Shader::inUse]->setmat4("transform", Camera::cameras[Camera::inUse]->GetTransform());
        Shader::shaders[Shader::inUse]->setfloatv3("CamPos", Camera::cameras[Camera::inUse]->CamPos);
        window.Render();
        signal_to_update.release();
    }
    uint64_t one = 1;
    write(ext, &one, sizeof(uint64_t));
    watchShaders.join();
    updateThread.join();
    return 0;
}