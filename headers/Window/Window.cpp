
#include "Window/Window.h"

WindowSDL::WindowSDL(bool full_screen): deltaTime(0.0f), MouseCaptured(false), Dragging(false), state(nullptr){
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

    pickerShader = new Shader("/home/saros/Cpp/GLSL/Picking/Pickingvert.glsl", "/home/saros/Cpp/GLSL/Picking/Pickingfrag.glsl");
    Shader::shaders[MAX_SHADER_COUNT - 1] = pickerShader;

    Shader* defaultShader = new Shader("/home/saros/Cpp/GLSL/Lighting/Lvert.glsl", "/home/saros/Cpp/GLSL/Lighting/Lfrag.glsl");
    Shader::shaders[0] = defaultShader;
    Shader::Use(0);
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

    defaultShader->setint("utex", 0);

    selectedNode = SceneNode::getRootNode();// parent of all

    SDL_ShowWindow(window);
}

void WindowSDL::PollEvents(bool& quit) {
    static Uint64 last = SDL_GetTicks(); // Static to persist between calls
    Uint64 now = SDL_GetTicks();
    deltaTime = (now - last) / 1000.0f; // Convert to seconds for consistency
    last = now;
    
    state = SDL_GetKeyboardState(nullptr);
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (!MouseCaptured) ImGui_ImplSDL3_ProcessEvent(&event);

        switch (event.type) {
            case SDL_EVENT_WINDOW_RESIZED:
                SDL_GetWindowSize(window, &width, &height);
                glViewport(0, 0, width, height);
                break;

            case SDL_EVENT_KEY_DOWN:
                if (state[SDL_SCANCODE_M]) {
                    MouseCaptured = !MouseCaptured;
                    SDL_SetWindowRelativeMouseMode(this->GetNativeWindow(), MouseCaptured);
                }
                if (state[SDL_SCANCODE_BACKSPACE] && selectedNode->parentNode) {
                    selectedNode = selectedNode->parentNode;
                }
                if (state[SDL_SCANCODE_ESCAPE]) {
                    quit = true;
                }
                break;

            case SDL_EVENT_QUIT:
                quit = true;
                break;

            case SDL_EVENT_MOUSE_BUTTON_DOWN:
                if (event.button.button == SDL_BUTTON_LEFT) {
                    Dragging = true;
                    // if (event.button.clicks == 2) selectedNode = ExtractNode(event.button.x, event.button.y);
                }
                break;

            case SDL_EVENT_MOUSE_BUTTON_UP:
                if (event.button.button == SDL_BUTTON_LEFT) Dragging = false;
                break;

            default:
                break;
        }
        if (ImGui::IsMouseHoveringRect(ImVec2((1 - RATIO) * width, 0), ImVec2(width - 5, height-5), false)) break;
        // else if(camera) camera->ProcessEvent(event);
        camera->ProcessEvent(event);
        // if (ImGui::IsMouseHoveringRect(ImVec2(0, 0), ImVec2((1 - RATIO) * width, height-5), false)) INodeTree(selectedNode, ImGuiTreeNodeFlags_SpanAvailWidth);
    } // FIXME: there should be a function "updateDirection" in Camera class to update TarPos and Up based on the orientation PERFRAME.
}

void WindowSDL::RenderFrameBuffer() const{
    
    glBindFramebuffer(GL_FRAMEBUFFER, pickingFBO);
    glViewport(0, 0, width, height);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    Shader::Use(MAX_SHADER_COUNT - 1);
    pickerShader->setmat4("transform", camera->GetTransform());
    selectedNode->pDraw();
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

SceneNode* WindowSDL::ExtractNode(float x, float y) const {
    RenderFrameBuffer();
    glBindFramebuffer(GL_FRAMEBUFFER, pickingFBO);
    unsigned char pixel[3];
    glReadPixels(x, height - y, 1, 1, GL_RGB, GL_UNSIGNED_BYTE, pixel);
    int index = SceneNode::DecodeColor(static_cast<int>(pixel[0]), static_cast<int>(pixel[1]), static_cast<int>(pixel[2]));
    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    if (index > selectedNode->childrenCount){ // FIXME: Should be better than this. we should consider the background color also.
        return selectedNode;                  // Also this have a limit of 255*255*255 = 16 581 375 per parnt node. This implmentation by scene graphs is better than plane objects by the object capacity.
    }
    // std::cout << "this: " << selectedNode->label << " which: " << selectedNode->children[index]->label << " color: " << static_cast<int>(pixel[0]) << static_cast<int>(pixel[1]) << static_cast<int>(pixel[2]) << std::endl;
    return selectedNode;//selectedNode->children[index];
}

void WindowSDL::Draw(){
    if (selectedNode) selectedNode->Update();
    IInit();
    ITest();
    IRender();
    SDL_GL_SwapWindow(window);
}

void WindowSDL::Close() {
    if (pickerShader) delete pickerShader;
    if (Shader::shaders[0]) delete Shader::shaders[0];
    glDeleteFramebuffers(1, &pickingFBO);
    glDeleteTextures(1, &pickingTexture);
    glDeleteRenderbuffers(1, &depthRBO);
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplSDL3_Shutdown();
    ImGui::DestroyContext();
    if (context) SDL_GL_DestroyContext(context);
    if (window) SDL_DestroyWindow(window);
    SDL_Quit();
}
void WindowSDL::IInit() const{
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplSDL3_NewFrame();
    ImGui::NewFrame();
}

void WindowSDL::IRender() const{
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

void WindowSDL::ISceneInfo() const{
    ImGui::Text("FPS: %.1f", ImGui::GetIO().Framerate);
    if (selectedNode) ImGui::Text("Number of objects: %d", selectedNode->childrenCount);
}

void WindowSDL::ICameraOptions(){
    static int item_current = 0;
    const char* items[] = { "Camera 1", "Camera 2", "Camera 3" };
    ImGui::Combo("Select Camera", &item_current, items, IM_ARRAYSIZE(items));

    ImGui::BeginChild("camera info", ImVec2((width * RATIO) - 100, 85));
    ImGui::Text("Here goes camera info: ");
    ImGui::EndChild();

    ImGui::SameLine((width * RATIO) - 90, 1);
    ImGui::BeginGroup();
    ImGui::Button("Use", ImVec2(60, 25));
    ImGui::Button("Delete", ImVec2(60, 25));
    ImGui::Button("Options", ImVec2(60, 25));
    ImGui::EndGroup();
}
void WindowSDL::INodeTree(SceneNode* node, ImGuiTreeNodeFlags flags){
    if (node->selected) flags |= flags;  

    bool opened = ImGui::TreeNodeEx(node->label, flags);
    if (ImGui::IsItemClicked() && !ImGui::IsItemToggledOpen())node->_ChangeSelectedState(!node->selected);
    ImGui::SameLine();
    if (ImGui::BeginPopupContextItem(node->label)) {
        if (ImGui::MenuItem("Add Child")) {
            // Add a new child node
        }
        if (ImGui::MenuItem("Delete")) {
            // Delete the node
        }
        ImGui::EndPopup();
    }
    if (node->selected)
        ImGui::TextColored(ImVec4(0.2f, 1.0f, 0.2f, 1.0f), "[*]");
    else
        ImGui::TextColored(ImVec4(0.5f, 0.5f, 0.5f, 0.7f), "[ ]");

    if (opened){
        for (int i = 0; i < node->childrenCount; ++i){
            SceneNode* child = node->children[i];
            if (child->childrenCount != 0) INodeTree(child);
            else ImGui::Checkbox(child->label, &child->selected);
        }
        ImGui::TreePop();
    }

}
void WindowSDL::MeshOptions(){
    static int item_current = 0;
    const char* items[] = { "Mesh 1", "Mesh 2", "Mesh 3" };
    ImGui::Combo("Select Mesh", &item_current, items, IM_ARRAYSIZE(items));

    ImGui::BeginChild("mesh info", ImVec2((width * RATIO) - 100, 65));
    ImGui::Text("Here goes mesh info: ");
    ImGui::EndChild();

    ImGui::SameLine((width * RATIO) - 90, 1);
    ImGui::BeginGroup();
    ImGui::Button("Use", ImVec2(60, 25));
    ImGui::Button("Delete", ImVec2(60, 25));
    ImGui::Button("Options", ImVec2(60, 25));
    ImGui::EndGroup();
}
void WindowSDL::INodeOptions(){
    ImGui::BeginChild("object", ImVec2((width * RATIO), 0), 1|ImGuiChildFlags_AutoResizeY);
    ImGui::EndChild();
}
void WindowSDL::ILog() const {
    ImGui::BeginChild("log", ImVec2(width * RATIO, 100), 1);
    static char logs[255];
    // Example: logs.push_back("[" + timestamp + "] Info: Node selected");
    ImGui::BeginListBox("##log");
    for (const auto& log : logs) {
        ImGui::Text("%s", logs);
    }
    ImGui::EndListBox();
    ImGui::EndChild();
}
void WindowSDL::IOpenglOptions() const{

    ImGui::Button("option 1", ImVec2(60, 25)); ImGui::SameLine(70, 10);
    ImGui::Button("option 2", ImVec2(60, 25));
    ImGui::Button("option 3", ImVec2(60, 25)); ImGui::SameLine(70, 10);
    ImGui::Button("option 4", ImVec2(60, 25));

}
void WindowSDL::IColorOptions(){
    static ImVec4 bg_color = ImVec4(0, 0, 0, 1);
    static ImVec4 light_color = ImVec4(0, 0, 0, 1);

    if (ImGui::ColorEdit3("BG color", (float*)&bg_color)) glClearColor(bg_color.x, bg_color.y, bg_color.z, bg_color.w);
    ImGui::ColorEdit3("Light color", (float*)&light_color);
}
void WindowSDL::ISimulationOptions(){
    ImGui::BeginChild("simulation", ImVec2((width * RATIO), 100), 1);
    static bool on = false;
    static float dt = 1;
    static const char* mes = "Play";

    ImGui::SliderFloat("dt", &dt, 0.0f, 1.0f); 
    
    if (ImGui::Button(mes, ImVec2((width * RATIO), 30))){
        on = !on;
        if (on) mes = "Stop";
        else mes = "Play";
        }
    ImGui::Button("Load", ImVec2(((width * RATIO)-30)/2, 30)); ImGui::SameLine(((width * RATIO)+30)/2, 1);
    ImGui::Button("Save", ImVec2(((width * RATIO)-30)/2, 30));
    ImGui::EndChild();
}
void WindowSDL::IGraph(){
    ImGui::BeginChild("graph", ImVec2((width * RATIO), 100), 1);
    static float frameTimes[100] = {0};
    static int frameIndex = 0;
    frameTimes[frameIndex % 100] = ImGui::GetIO().DeltaTime * 1000.0f; // ms
    frameIndex++;
    ImGui::PlotLines("Frame Time (ms)", frameTimes, 100, frameIndex % 100, NULL, 0.0f, 50.0f, ImVec2((width * RATIO), 60));
    ImGui::EndChild();
}
void WindowSDL::ITest(){
    ImVec2 Size = ImVec2((width * RATIO) + 5, height);
    ImVec2 Pos = ImVec2((1 - RATIO) * width - 5, 0);
    ImGui::SetNextWindowSize(Size);
    ImGui::SetNextWindowPos(Pos);
    ImGui::Begin("Control Panel", (bool*)false, ImGuiWindowFlags_NoTitleBar);
    if (ImGui::CollapsingHeader("INodeOptions")) INodeOptions();
    if (ImGui::CollapsingHeader("ISimulationOptions")) ISimulationOptions();
    if (ImGui::CollapsingHeader("Graphing")) IGraph();
    if (ImGui::BeginTabBar("ControlPanelTabs")) {
        if (ImGui::BeginTabItem("Scene")) {
            ISceneInfo();
            if(selectedNode) INodeTree(selectedNode);
            IColorOptions();
            ImGui::EndTabItem();
        }
        if (ImGui::BeginTabItem("Camera")) {
            ICameraOptions();
            ImGui::EndTabItem();
        }
        if (ImGui::BeginTabItem("File")) {
            MeshOptions();
            ImGui::EndTabItem();
        }
        if (ImGui::BeginTabItem("OpenGL")) {
            IOpenglOptions();
            ImGui::EndTabItem();
        }

        ImGui::EndTabBar();
    }
    ILog();
    ImGui::End();
}
