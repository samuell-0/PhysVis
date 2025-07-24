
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

    pickerShader = new Shader("/home/saros/Cpp/GLSL/Picking/Pickingvert.glsl", "/home/saros/Cpp/GLSL/Picking/Pickingfrag.glsl");
    Shader::shaders[MAX_SHADER_COUNT - 1] = pickerShader;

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
        else if (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_BACKSPACE && selectedNode->parentNode) selectedNode = selectedNode->parentNode;
        else if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN && event.button.button == SDL_BUTTON_LEFT){
            Dragging = true;
            if (event.button.clicks == 2) selectedNode = ExtractNode(event.button.x, event.button.y);
        }
        else if (event.type == SDL_EVENT_MOUSE_BUTTON_UP && event.button.button == SDL_BUTTON_LEFT) Dragging = false;
        else if (event.type == SDL_EVENT_MOUSE_MOTION | SDL_EVENT_MOUSE_WHEEL) camera->ProcessEvent(event);
    }
}
void WindowSDL::RenderFrameBuffer() const{
    
    glBindFramebuffer(GL_FRAMEBUFFER, pickingFBO);
    glViewport(0, 0, width, height);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    Shader::Use(MAX_SHADER_COUNT-1);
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
        return selectedNode;                  // Also this have a limit of 255*3 = 765. btw this implmentation by scene graphs is better than plane objects by the object capacity.
    }
    std::cout << "this: " << selectedNode->label << " which: " << selectedNode->children[index]->label << " color: " << static_cast<int>(pixel[0]) << static_cast<int>(pixel[1]) << static_cast<int>(pixel[2]) << std::endl;
    return selectedNode->children[index];
}

void WindowSDL::Draw(){
    selectedNode->Update();
    IInit();
    ITest();
    IRender();
    SDL_GL_SwapWindow(window);
}

void WindowSDL::Close() {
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
    ImGui::BeginChild("info", ImVec2((width * RATIO), 80), ImGuiChildFlags(true), ImGuiChildFlags(true));
    ImGui::Text("Number of objects: "); ImGui::SameLine(150, 1); ImGui::Text("100");
    ImGui::Text("Number of triangles: "); ImGui::SameLine(150, 1); ImGui::Text("100");
    ImGui::Text("Number of vertices: "); ImGui::SameLine(150, 1); ImGui::Text("100");
    ImGui::Text("FPS: "); ImGui::SameLine(150, 1); ImGui::Text("60");
    ImGui::EndChild();
}
void WindowSDL::ICameraOptions(){
    ImGui::BeginChild("camera", ImVec2((width * RATIO), 120), ImGuiChildFlags(true), ImGuiChildFlags(true));
    static int item_current = 0;
    const char* items[] = { "Camera 1", "Camera 2", "Camera 3" };
    ImGui::Combo("Select Camera", &item_current, items, IM_ARRAYSIZE(items));

    ImGui::BeginChild("camera info", ImVec2((width * RATIO) - 100, 85), ImGuiChildFlags(true), ImGuiChildFlags(true));
    ImGui::Text("Here goes camera info: ");
    ImGui::EndChild();

    ImGui::SameLine((width * RATIO) - 90, 1);
    ImGui::BeginGroup();
    ImGui::Button("Use", ImVec2(60, 25));
    ImGui::Button("Delete", ImVec2(60, 25));
    ImGui::Button("Options", ImVec2(60, 25));
    ImGui::EndGroup();
    ImGui::EndChild();
}
void collectNodes(SceneNode* node){
    ImGui::TreeNode(node->label);
}

void WindowSDL::INodeOptions(){  // Just select it by the picker!
    // ImGui::BeginChild("object", ImVec2((width * RATIO), 120), ImGuiChildFlags(true), ImGuiChildFlags(true));
    // collectNodes(selectedNode);
    
    // ImGui::BeginChild("object info", ImVec2((width * RATIO) - 100, 85), ImGuiChildFlags(true), ImGuiChildFlags(true));
    // ImGui::Text("Here goes object info: ");
    // ImGui::Text(selectedNode->label);
    // ImGui::EndChild();
    // ImGui::SameLine((width * RATIO) - 90, 1);
    // ImGui::BeginGroup();
    // ImGui::Button("Save", ImVec2(60, 25));
    // ImGui::Button("Delete", ImVec2(60, 25));
    // ImGui::Button("Options", ImVec2(60, 25));
    // ImGui::EndGroup();
    // ImGui::EndChild();

    // static int selected = -1;

    // ImGuiTreeNodeFlags base_flags = ImGuiTreeNodeFlags_OpenOnArrow | ImGuiTreeNodeFlags_OpenOnDoubleClick;

    // for (int node_id = 0; node_id < 5; node_id++)
    // {
    //     ImGuiTreeNodeFlags node_flags = base_flags;
    //     if (selected == node_id)
    //         node_flags |= ImGuiTreeNodeFlags_Selected;

    //     bool node_open = ImGui::TreeNodeEx((void*)(intptr_t)node_id, node_flags, "Node %d", node_id);

    //     // Make the whole node selectable (the label + arrow)
    //     if (ImGui::IsItemClicked())
    //         selected = node_id;

    //     if (node_open)
    //     {
    //         ImGui::Text("Content of node %d", node_id);
    //         ImGui::TreePop();
    //     }
    // }

    static int selected_id = -1;

    ImGuiTreeNodeFlags base_flags =
        ImGuiTreeNodeFlags_OpenOnArrow |
        ImGuiTreeNodeFlags_OpenOnDoubleClick |
        ImGuiTreeNodeFlags_SpanAvailWidth;

    // Root nodes
    for (int root = 0; root < 2; ++root)
    {
        int root_id = 100 + root;
        ImGuiTreeNodeFlags root_flags = base_flags;
        if (selected_id == root_id)
            root_flags |= ImGuiTreeNodeFlags_Selected;

        bool root_open = ImGui::TreeNodeEx((void*)(intptr_t)root_id, root_flags, "Root %d", root);
        if (ImGui::IsItemClicked())
            selected_id = root_id;

        if (root_open)
        {
            // Child nodes
            for (int child = 0; child < 3; ++child)
            {
                int child_id = root_id * 10 + child;
                ImGuiTreeNodeFlags child_flags = base_flags;
                if (selected_id == child_id)
                    child_flags |= ImGuiTreeNodeFlags_Selected;

                bool child_open = ImGui::TreeNodeEx((void*)(intptr_t)child_id, child_flags, "Child %d.%d", root, child);
                if (ImGui::IsItemClicked())
                    selected_id = child_id;

                if (child_open)
                {
                    // Leaf nodes
                    for (int leaf = 0; leaf < 2; ++leaf)
                    {
                        int leaf_id = child_id * 10 + leaf;
                        ImGuiTreeNodeFlags leaf_flags = base_flags | ImGuiTreeNodeFlags_Leaf | ImGuiTreeNodeFlags_NoTreePushOnOpen;
                        if (selected_id == leaf_id)
                            leaf_flags |= ImGuiTreeNodeFlags_Selected;

                        ImGui::TreeNodeEx((void*)(intptr_t)leaf_id, leaf_flags, "Leaf %d.%d.%d", root, child, leaf);
                        if (ImGui::IsItemClicked())
                            selected_id = leaf_id;
                        // No TreePop needed for Leaf node (NoTreePushOnOpen)
                    }

                    ImGui::TreePop(); // child
                }
            }

            ImGui::TreePop(); // root
        }
    }


}

void WindowSDL::ILog() const{
    ImGui::BeginChild("log", ImVec2(width * RATIO, 100), ImGuiChildFlags(true), ImGuiChildFlags(true));
    ImGui::Text("Here goes debug results: ");
    ImGui::EndChild();
}
void WindowSDL::IOpenglOptions() const{
    ImGui::BeginChild("opengl", ImVec2((width * RATIO), 80), ImGuiChildFlags(true), ImGuiChildFlags(true));

    ImGui::Button("option 1", ImVec2(60, 25)); ImGui::SameLine(70, 10);
    ImGui::Button("option 2", ImVec2(60, 25));
    ImGui::Button("option 3", ImVec2(60, 25)); ImGui::SameLine(70, 10);
    ImGui::Button("option 4", ImVec2(60, 25));

    ImGui::EndChild();
}
void WindowSDL::IColorOptions(){
    ImGui::BeginChild("colors", ImVec2((width * RATIO), 60), ImGuiChildFlags(true), ImGuiChildFlags(true));

    static ImVec4 bg_color = ImVec4(0, 0, 0, 1);
    static ImVec4 light_color = ImVec4(0, 0, 0, 1);

    if (ImGui::ColorEdit3("BG color", (float*)&bg_color)) glClearColor(bg_color.x, bg_color.y, bg_color.z, bg_color.w);
    ImGui::ColorEdit3("Light color", (float*)&light_color);

    ImGui::EndChild();
}
void WindowSDL::ISimulationOptions(){
    ImGui::BeginChild("simulation", ImVec2((width * RATIO), 100), ImGuiChildFlags(true), ImGuiChildFlags(true));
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
    ImGui::BeginChild("graph", ImVec2((width * RATIO), 100), ImGuiChildFlags(true), ImGuiChildFlags(true));
    const float values[12] = {1.3f, 4.90f, 3.4f, 1.1f, 2.0f, 7.1f, 0.9f, 8.1f, 3.6f, 2.3f, 1.3f, 0.6f};
    // , const char* overlay_text = NULL, float scale_min = FLT_MAX,
    // float scale_max = FLT_MAX, ImVec2 graph_size = ImVec2(0, 0), int stride = sizeof(float)
    static int offset = 0;
    ImGui::PlotLines("graph", values, 12, offset, NULL, FLT_MAX, FLT_MAX, ImVec2((width * RATIO), 60));
    ImGui::SliderInt("offset", &offset, 0, 12);
    ImGui::EndChild();
}
void WindowSDL::ITest(){
    ImVec2 Size = ImVec2((width * RATIO), height);
    ImVec2 Pos = ImVec2((1 - RATIO) * width, 0);
    ImGui::Begin("Control Panel");
    ImGui::SetWindowPos("Control Panel", Pos, ImGuiCond(1));
    ImGui::SetWindowSize("Control Panel", Size, ImGuiCond(1));

    ISceneInfo();
    ICameraOptions();
    INodeOptions();
    IOpenglOptions();
    IColorOptions();
    ISimulationOptions();
    IGraph();
    // ImGui::TreeNode("hi ig");
    // ImGui::TreePop();
    // ImGui::ShowDemoWindow();

    ImGui::End();
}

