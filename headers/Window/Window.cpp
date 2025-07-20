
#include "Window/Window.h"

WindowSDL::WindowSDL(bool full_screen){
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD))
    {
        printf("Error: SDL_Init(): %s\n", SDL_GetError());
        std::exit(-1);
    }
    Uint32 flags = SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE;
    if (full_screen) flags |= SDL_WINDOW_FULLSCREEN;
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_MULTISAMPLEBUFFERS, 1);
    SDL_GL_SetAttribute(SDL_GL_MULTISAMPLESAMPLES, 4);


    window = SDL_CreateWindow("SDL OpenGL", 1000, 700, flags);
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

    {
    // Generate and bind a framebuffer Mesh for color picking
    glGenFramebuffers(1, &pickingFBO);
    glBindFramebuffer(GL_FRAMEBUFFER, pickingFBO);

    // Generate and bind a texture to store the color picking results
    glGenTextures(1, &pickingTexture);
    glBindTexture(GL_TEXTURE_2D, pickingTexture);

    // Generate and bind a renderbuffer for depth testing in the picking pass
    glGenRenderbuffers(1, &depthRBO);
    glBindRenderbuffer(GL_RENDERBUFFER, depthRBO);

    // Allocate storage for the picking texture (RGB8, no initial data)
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB8, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, nullptr);
    // Set texture filtering to nearest for accurate color picking
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    // Attach the texture to the framebuffer as the color attachment
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, pickingTexture, 0);
    GLenum buffers[] = { GL_COLOR_ATTACHMENT0 };
    glDrawBuffers(1, buffers);


    // Allocate storage for the depth renderbuffer
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT24, width, height);
    // Attach the renderbuffer to the framebuffer as the depth attachment
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, depthRBO);
    
    // Check if the framebuffer is complete and ready for rendering
    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
        std::cerr << "Picking FBO not complete!\n";
    }
    // Unbind the framebuffer to avoid accidental rendering to it
    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    }
    glEnable(GL_MULTISAMPLE);
    glEnable(GL_DEPTH_TEST);

    Shader* defaultShader = new Shader("/home/saros/Cpp/GLSL/Lighting/Lvert.glsl", "/home/saros/Cpp/GLSL/Lighting/Lfrag.glsl");
    Shader::shaders[0] = defaultShader;
    Shader::Use(0);
    glm::vec3 pointLightPositions[4] = {
    glm::vec3( 0.7f, 0.2f, 2.0f),
    glm::vec3( 2.3f, -3.3f, -4.0f),
    glm::vec3(-4.0f, 2.0f, -12.0f),
    glm::vec3( 0.0f, 0.0f, -3.0f)
    };
    defaultShader->setfloatv3("pointLights[0].lightPos", 0.7f, 0.2f, 2.0f);
    defaultShader->setfloatv3("pointLights[0].lightColor", 1, 1, 1);
    defaultShader->setfloat("pointLights[0].constant", 1.0f);
    defaultShader->setfloat("pointLights[0].linear", 0.027f);
    defaultShader->setfloat("pointLights[0].quadratic", 0.0028f);

    defaultShader->setfloatv3("pointLights[1].lightPos", 2.3f, -3.3f, -4.0f);
    defaultShader->setfloatv3("pointLights[1].lightColor", 1, 1, 1);
    defaultShader->setfloat("pointLights[1].constant", 1.0f);
    defaultShader->setfloat("pointLights[1].linear", 0.027f);
    defaultShader->setfloat("pointLights[1].quadratic", 0.0028f);

    SDL_ShowWindow(window);

}

void WindowSDL::PollEvents(bool& quit){
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        ImGui_ImplSDL3_ProcessEvent(&event);
        // if (event.type == SDL_EVENT_WINDOW_RESIZED) {
        //     SDL_GetWindowSize(window, &width, &height);
        //     glViewport(0, 0, width, height);
        // }

        //if "m" is touched mouse capture is toggled
        
        if (event.type == SDL_EVENT_QUIT) quit = true;

        else if (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_M) {
            MouseCaptured = !MouseCaptured;
            SDL_SetWindowRelativeMouseMode(this->GetNativeWindow(), MouseCaptured);
        }
        else if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN && event.button.button == SDL_BUTTON_LEFT){
            Dragging = true;
            // if (event.button.clicks == 2) SelectedMesh = ExtractMesh(event.button.x, event.button.y);
        }

        else if (event.type == SDL_EVENT_MOUSE_BUTTON_UP && event.button.button == SDL_BUTTON_LEFT) Dragging = false;

        else if (event.type == SDL_EVENT_MOUSE_MOTION | SDL_EVENT_MOUSE_WHEEL) camera->ProcessEvent(event);

        // if (MouseCaptured && userEventHandler) userEventHandler(event, quit);
    }
}
// void WindowSDL::RenderFrameBuffer() const{
    
//     glBindFramebuffer(GL_FRAMEBUFFER, pickingFBO);
//     glViewport(0,0,width,height);
//     glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);

//     pickerShader->use();
//     pickerShader->setmat4("transform", GetCamera()->GetTransform());

//     for (int i = 0; i < Mesh::Size; ++i){
//         Mesh* Mesh = Mesh::Meshs[i];
//         if (Mesh == nullptr) break;
//         pickerShader->setfloatv3("ObjColor", Mesh->GetEncodedColor().x, Mesh->GetEncodedColor().y, Mesh->GetEncodedColor().z);
//         Mesh->ArrDraw();
//     }
// }

// Mesh* WindowSDL::ExtractMesh(float x, float y) const {
//     RenderFrameBuffer();
//     unsigned char pixel[3];
//     glReadPixels(x, height - y, 1, 1, GL_RGB, GL_UNSIGNED_BYTE, pixel);
//     int index = Mesh::GetDecodedID(static_cast<int>(pixel[0]), static_cast<int>(pixel[1]), static_cast<int>(pixel[2]));
//     glBindFramebuffer(GL_FRAMEBUFFER, 0);
//     if (Mesh::Meshs[index]==nullptr){// sometimes this is not a nullptr. I have no clue why.
//         std::cout << "Null"<< std::endl;
//         return SelectedMesh;
//     }
//     std::cout << "ID: " << Mesh::Meshs[index]->GetID() << "index: " << index << std::endl;
//     return Mesh::Meshs[index];
// }



void WindowSDL::Close() {
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplSDL3_Shutdown();
    ImGui::DestroyContext();
    if (context) SDL_GL_DestroyContext(context);
    if (window) SDL_DestroyWindow(window);
    SDL_Quit();
}

// std::function<void(const SDL_Event&, bool&)> userEventHandler;
