
#include "Window/Window.h"

WindowSDL::WindowSDL(){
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


    window = SDL_CreateWindow("SDL OpenGL", 1000, 700, SDL_WINDOW_OPENGL );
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
    // Generate and bind a framebuffer object for color picking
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
    // Picker shader setup
    pickerShader = new Shader("/home/saros/Cpp/GLSL/Picking/Pickingvert.glsl", "/home/saros/Cpp/GLSL/Picking/Pickingfrag.glsl");
    pickerShader->check_success();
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
        if (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_M) {
            MouseCaptured = !MouseCaptured;
            SDL_SetWindowRelativeMouseMode(this->GetNativeWindow(), MouseCaptured);
        }
        else if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN && event.button.button == SDL_BUTTON_LEFT){
            Dragging = true;
            if (event.button.clicks == 2) SelectedObject = ExtractObject(event.button.x, event.button.y);
        }

        else if (event.type == SDL_EVENT_MOUSE_BUTTON_UP && event.button.button == SDL_BUTTON_LEFT) Dragging = false;

        else if (event.type == SDL_EVENT_MOUSE_MOTION) camera->ProcessEvent(event, quit);

        // if (MouseCaptured && userEventHandler) userEventHandler(event, quit);
    }
}
void WindowSDL::RenderFrameBuffer() const{
    
    glBindFramebuffer(GL_FRAMEBUFFER, pickingFBO);
    glDrawBuffer(GL_COLOR_ATTACHMENT0);
    glViewport(0, 0, width, height);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    pickerShader->use();
    pickerShader->setmat4("transform", GetCamera()->GetTransform());

    for (int i = 0; i < Object::Size; ++i){
        Object* object = Object::objects[i];
        if (object == nullptr) break;
        pickerShader->setmat4("Model", object->GetModel());
        std::cout << "Object ID: " << i << " Color: " << object->GetEncodeIDToColor().x << ", " << object->GetEncodeIDToColor().y << ", " << object->GetEncodeIDToColor().z << std::endl;
        pickerShader->setfloatv3("ObjColor", object->GetEncodeIDToColor().x, object->GetEncodeIDToColor().y, object->GetEncodeIDToColor().z);
        object->ArrDraw(false);
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
    }
}

Object* WindowSDL::ExtractObject(float x, float y) const {
    RenderFrameBuffer();
    glBindFramebuffer(GL_FRAMEBUFFER, pickingFBO);
    unsigned char pixel[3];
    glReadPixels(x, y, 1, 1, GL_RGB, GL_UNSIGNED_BYTE, pixel);
    // std::cout << "Mouse Position: " << x << ", " << y << std::endl;
    std::cout << "Pixel color: " << static_cast<int>(pixel[0]) << " " << static_cast<int>(pixel[1]) << " " << static_cast<int>(pixel[2]) << std::endl;
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    return SelectedObject;
}

Camera* WindowSDL::GetCamera() const{
    return camera;
}

void WindowSDL::SetCamera(Camera* cam){ camera = cam; }

void WindowSDL::SwapBuffers(){ SDL_GL_SwapWindow(window); }

WindowSDL* WindowSDL::GetWinowPointer(){ return this; }

bool WindowSDL::GetMouseState() const{ return MouseCaptured; }

bool WindowSDL::GetDragState() const{ return Dragging; }

SDL_Window* WindowSDL::GetNativeWindow() const { return window; }

float WindowSDL::GetWidth() const{ return width; }

float WindowSDL::GetHeight()const{ return height; }


std::function<void(const SDL_Event&, bool&)> userEventHandler;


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
