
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

    Shader* defaultShader = new Shader("/home/saros/Cpp/GLSL/Lighting/Lvert.glsl", "/home/saros/Cpp/GLSL/Lighting/Lfrag.glsl");
    Shader::Use(1);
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
    for (int i = 0; i < Shader::shaderCount; ++i) {
        delete Shader::shaders[i];
        Shader::shaders[i] = nullptr;
    }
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

void WindowSDL::ISceneInfo() const {
    // Scene Overview
    if (ImGui::CollapsingHeader("Scene Overview", ImGuiTreeNodeFlags_DefaultOpen)) {
        ImGui::Text("FPS: %.1f (Frame Time: %.2f ms)", ImGui::GetIO().Framerate, 1000.0f / ImGui::GetIO().Framerate);
        ImGui::Text("Selected Node: %s", selectedNode ? selectedNode->label : "None");

        // Scene stats
        int totalNodes = 0;
        int totalMeshes = 0;
        auto countNodes = [](SceneNode* node, int& nodes, int& meshes, auto& countNodesRef) -> void {
            if (!node) return;
            nodes++;
            if (node->mesh) meshes++;
            for (int i = 0; i < node->childrenCount; ++i) {
                countNodesRef(node->children[i], nodes, meshes, countNodesRef);
            }
        };
        countNodes(SceneNode::getRootNode(), totalNodes, totalMeshes, countNodes);
        ImGui::Text("N Nodes: %d", totalNodes);
        ImGui::Text("N Meshes: %d", totalMeshes);

        // Prototype: Toggle wireframe mode
        static bool wireframe = false;
        if (ImGui::Checkbox("Wireframe Mode", &wireframe)) {
            glPolygonMode(GL_FRONT_AND_BACK, wireframe ? GL_LINE : GL_FILL);
        }
        if (ImGui::IsItemHovered()) {
            ImGui::SetTooltip("Toggles wireframe rendering for all meshes.");
        }
    }

    // Scene Hierarchy
    if (ImGui::CollapsingHeader("Scene Hierarchy")) {
        auto drawNode = [this](SceneNode* node, auto& drawNodeRef) -> void {
            if (!node) return;
            ImGuiTreeNodeFlags flags = ImGuiTreeNodeFlags_OpenOnArrow;
            if (node == selectedNode) flags |= ImGuiTreeNodeFlags_Selected;
            if (node->childrenCount == 0) flags |= ImGuiTreeNodeFlags_Leaf;

            bool open = ImGui::TreeNodeEx(node->label, flags);
            if (ImGui::IsItemClicked()) {
                // selectedNode = node; // Update selected node
            }
            // Prototype: Drag-and-drop to reparent
            if (ImGui::BeginDragDropSource()) {
                ImGui::SetDragDropPayload("SceneNode", &node, sizeof(SceneNode*));
                ImGui::Text("Reparent node: %s", node->label);
                ImGui::EndDragDropSource();
            }
            if (ImGui::BeginDragDropTarget()) {
                if (const ImGuiPayload* payload = ImGui::AcceptDragDropPayload("SceneNode")) {
                    SceneNode* draggedNode = *(SceneNode**)payload->Data;
                    if (draggedNode != node && draggedNode->parentNode != node) {
                        // Remove from old parent
                        if (draggedNode->parentNode) {
                            for (int i = 0; i < draggedNode->parentNode->childrenCount; ++i) {
                                if (draggedNode->parentNode->children[i] == draggedNode) {
                                    draggedNode->parentNode->children[i] = nullptr;
                                    draggedNode->parentNode->childrenCount--;
                                    for (int j = i; j < draggedNode->parentNode->childrenCount; ++j) {
                                        draggedNode->parentNode->children[j] = draggedNode->parentNode->children[j + 1];
                                        draggedNode->parentNode->children[j]->id = j;
                                    }
                                    break;
                                }
                            }
                        }
                        // Add to new parent
                        node->AddChild(draggedNode);
                    }
                }
                ImGui::EndDragDropTarget();
            }
            if (open) {
                for (int i = 0; i < node->childrenCount; ++i) {
                    drawNodeRef(node->children[i], drawNodeRef);
                }
                ImGui::TreePop();
            }
        };
        drawNode(SceneNode::getRootNode(), drawNode);
    }

    // Selected Node Properties
    if (selectedNode && ImGui::CollapsingHeader("Selected Node Properties")) {
        ImGui::Text("Label: %s", selectedNode->label);
        ImGui::Text("Children: %d", selectedNode->childrenCount);
        ImGui::Text("Has Mesh: %s", selectedNode->mesh ? "Yes" : "No");
        if (selectedNode->mesh) {
            ImGui::Text("Mesh Vertices: %d", selectedNode->mesh->positionsCount);
            ImGui::Text("Mesh Indices: %d", selectedNode->mesh->indicesCount);
        }
        // Transform controls
        glm::vec3 scale = selectedNode->modalScale;
        if (ImGui::DragFloat3("Scale", glm::value_ptr(scale), 0.1f, 0.1f, 10.0f)) {
            selectedNode->Scale(scale / selectedNode->modalScale); // Relative scaling
        }
        glm::vec3 translation(0.0f);
        if (ImGui::DragFloat3("Translate", glm::value_ptr(translation), 0.1f)) {
            selectedNode->Translate(translation);
        }
        glm::vec3 rotation(0.0f);
        if (ImGui::DragFloat3("Rotate (Yaw/Pitch/Roll)", glm::value_ptr(rotation), 1.0f, -180.0f, 180.0f)) {
            selectedNode->Rotate(rotation.x, glm::vec3(0, 1, 0)); // Yaw
            selectedNode->Rotate(rotation.y, glm::vec3(1, 0, 0)); // Pitch
            selectedNode->Rotate(rotation.z, glm::vec3(0, 0, 1)); // Roll
        }
        // Color
        glm::vec3 color = selectedNode->color;
        if (ImGui::ColorEdit3("Color", glm::value_ptr(color))) {
            selectedNode->SetColor(color);
        }
        // Selection toggle
        ImGui::Checkbox("Selected", &selectedNode->selected);
    }
}
void WindowSDL::ICameraOptions() {
    // Camera Selection
    static int item_current = 0;
    const char* items[] = { "Camera 1 (Default)", "Camera 2 (Overhead)", "Camera 3 (Side View)" };
    if (ImGui::Combo("Select Camera Preset", &item_current, items, IM_ARRAYSIZE(items))) {
        // Prototype: Switch camera presets based on selection
        switch (item_current) {
        case 0:
            camera->CamPos = glm::vec3(0.0f, 0.0f, 5.0f);
            camera->orientation = glm::quatLookAt(glm::vec3(0, 0, -1), glm::vec3(0, 1, 0));
            break;
        case 1:
            camera->CamPos = glm::vec3(0.0f, 10.0f, 0.0f);
            camera->orientation = glm::quatLookAt(glm::vec3(0, -1, 0), glm::vec3(0, 0, 1)); // Looking down
            break;
        case 2:
            camera->CamPos = glm::vec3(10.0f, 0.0f, 0.0f);
            camera->orientation = glm::quatLookAt(glm::vec3(-1, 0, 0), glm::vec3(0, 1, 0)); // Looking from side
            break;
        }
        camera->UpdateOrientationVectors(); // Ensure vectors are updated after changes
    }

    // Basic Controls
    if (ImGui::CollapsingHeader("Basic Settings", ImGuiTreeNodeFlags_DefaultOpen)) {
        ImGui::SliderFloat("Camera Speed", &camera->sensitivity, 0.01f, 20.0f, "%.2f"); // Lowered min to 0.01f for finer control
        ImGui::SliderFloat("Field of View", &camera->fov, 10.0f, 170.0f, "%.1f"); // Expanded range for more flexibility
        ImGui::Checkbox("Clamp FOV", &camera->clampFov);
        if (camera->clampFov) {
            ImGui::Indent();
            ImGui::SliderFloat("Min FOV", &camera->minFov, 10.0f, camera->maxFov, "%.1f");
            ImGui::SliderFloat("Max FOV", &camera->maxFov, camera->minFov, 170.0f, "%.1f");
            ImGui::Unindent();
        }
        ImGui::Text("Aspect Ratio: %.2f (read-only)", camera->aspect); // Display current aspect
    }

    // Position and Orientation
    if (ImGui::CollapsingHeader("Position & Orientation")) {
        // Position controls
        glm::vec3& pos = camera->CamPos;
        if (ImGui::DragFloat3("Position", glm::value_ptr(pos), 0.1f, -100.0f, 100.0f)) {// glm::value_ptr is from #include <glm/gtc/type_ptr.hpp>
            // No need to update vectors unless orientation changes
        }

        // Prototype: Euler angles for orientation (converted to quaternion)
        static glm::vec3 eulerAngles(0.0f); // yaw, pitch, roll
        ImGui::DragFloat3("Euler Angles (Yaw/Pitch/Roll)", glm::value_ptr(eulerAngles), 1.0f, -180.0f, 180.0f);
        if (ImGui::Button("Apply Euler Angles")) {
            camera->orientation = glm::quat(glm::radians(eulerAngles));
            camera->UpdateOrientationVectors();
        }
        ImGui::SameLine();
        if (ImGui::Button("Reset Orientation")) {
            eulerAngles = glm::vec3(0.0f);
            camera->orientation = glm::quatLookAt(glm::vec3(0, 0, -1), glm::vec3(0, 1, 0));
            camera->UpdateOrientationVectors();
        }

        // Display current direction vectors (read-only)
        ImGui::Text("Front: %.2f, %.2f, %.2f", camera->front.x, camera->front.y, camera->front.z);
        ImGui::Text("Right: %.2f, %.2f, %.2f", camera->right.x, camera->right.y, camera->right.z);
        ImGui::Text("Up:    %.2f, %.2f, %.2f", camera->up.x, camera->up.y, camera->up.z);
    }

    // Advanced Projection Options
    if (ImGui::CollapsingHeader("Projection Settings")) {
        static float nearPlane = 0.1f;
        static float farPlane = 1000.0f;
        ImGui::SliderFloat("Near Plane", &nearPlane, 0.01f, 10.0f, "%.2f");
        ImGui::SliderFloat("Far Plane", &farPlane, 10.0f, 5000.0f, "%.0f");

        // Prototype: Toggle between perspective and orthographic (would require changes in GetTransform)
        static bool useOrtho = false;
        ImGui::Checkbox("Use Orthographic Projection (Prototype)", &useOrtho);
        if (useOrtho) {
            static float orthoSize = 10.0f;
            ImGui::SliderFloat("Ortho Size", &orthoSize, 1.0f, 100.0f, "%.1f");
            // Note: In GetTransform, you'd need to switch to glm::ortho if useOrtho is true
        }
    }

    // Movement Modes
    if (ImGui::CollapsingHeader("Movement Modes")) {
        static bool flyMode = true;
        ImGui::Checkbox("Fly Mode (vs Walk Mode)", &flyMode); // Prototype: In walk mode, constrain Y to ground level
        ImGui::SliderFloat("Mouse Sensitivity", &camera->sensitivity, 0.01f, 1.0f, "%.2f"); // Separate from general sensitivity
        // ImGui::Checkbox("Invert Mouse Y-Axis", &camera->invertMouseY); // Prototype flag
    }

    // Utility Buttons
    if (ImGui::Button("Reset All to Defaults")) {
        camera->sensitivity = 0.5f;
        camera->fov = 45.0f;
        camera->clampFov = true;
        camera->minFov = 30.0f;
        camera->maxFov = 90.0f;
        camera->CamPos = glm::vec3(0.0f, 0.0f, 1.0f);
        camera->orientation = glm::quatLookAt(glm::vec3(0, 0, -1), glm::vec3(0, 1, 0));
        camera->UpdateOrientationVectors();
        item_current = 0;
    }

    ImGui::SameLine();
    if (ImGui::Button("Randomize Position (Fun Prototype)")) {
        camera->CamPos = glm::vec3(rand() % 20 - 10, rand() % 20 - 10, rand() % 20 - 10);
    }

    // Tooltips example
    if (ImGui::IsItemHovered()) {
        ImGui::SetTooltip("Randomly moves the camera for testing!");
    }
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
// void WindowSDL::MeshOptions() {
    // Mesh Selection
    // static int selectedMeshIdx = 0;
    // std::vector<std::string> meshNames;
    // std::vector<Mesh*> validMeshes;
    // for (int i = 0; i < 20; ++i) { // Assuming Mesh::meshes size is 20
    //     if (Mesh::meshes[i]) {
    //         meshNames.push_back("Mesh " + std::to_string(i) + (Mesh::meshes[i]->positionsCount > 0 ? " (" + std::to_string(Mesh::meshes[i]->positionsCount) + " verts)" : ""));
    //         validMeshes.push_back(Mesh::meshes[i]);
    //     }
    // }
    // if (meshNames.empty()) {
    //     ImGui::Text("No meshes available.");
    //     return;
    // }
    // if (selectedMeshIdx >= validMeshes.size()) selectedMeshIdx = 0;
    // const char* comboPreview = meshNames[selectedMeshIdx].c_str();
    // if (ImGui::BeginCombo("Select Mesh", comboPreview)) {
    //     for (int i = 0; i < meshNames.size(); ++i) {
    //         bool isSelected = (selectedMeshIdx == i);
    //         if (ImGui::Selectable(meshNames[i].c_str(), isSelected)) {
    //             selectedMeshIdx = i;
    //         }
    //         if (isSelected) ImGui::SetItemDefaultFocus();
    //     }
    //     ImGui::EndCombo();
    // }

    // Mesh Info
    // ImGui::BeginChild("Mesh Info", ImVec2(0, 100), true);
    // Mesh* selectedMesh = validMeshes[selectedMeshIdx];
    // ImGui::Text("Vertices: %d", selectedMesh->positionsCount);
    // ImGui::Text("Indices: %d", selectedMesh->indicesCount);
    // ImGui::Text("Draw Mode: %s", selectedMesh->_indexEnum == GL_UNSIGNED_INT || selectedMesh->_indexEnum == GL_UNSIGNED_SHORT ? "Indexed" : "Array");
    // ImGui::Text("VBO: %u, EBO: %u, VAO: %u", selectedMesh->VBO, selectedMesh->EBO, selectedMesh->VAO);
    // ImGui::EndChild();

    // Mesh Actions
    // ImGui::BeginGroup();
    // if (ImGui::Button("Assign to Selected Node", ImVec2(120, 25)) && selectedNode) {
    //     selectedNode->mesh = selectedMesh;
    // }
    // if (ImGui::IsItemHovered()) {
    //     ImGui::SetTooltip("Assigns this mesh to the selected scene node.");
    // }
    // if (ImGui::Button("Delete Mesh", ImVec2(120, 25))) {
    //     // Prototype: Mark mesh for deletion
    //     delete Mesh::meshes[selectedMeshIdx];
    //     Mesh::meshes[selectedMeshIdx] = nullptr;
    //     selectedMeshIdx = 0;
    // }
    // if (ImGui::IsItemHovered()) {
    //     ImGui::SetTooltip("Deletes the mesh and removes it from the list.");
    // }
    // if (ImGui::Button("Duplicate Mesh", ImVec2(120, 25))) {
    //     // Prototype: Create a new mesh with the same data
    //     for (int i = 0; i < 20; ++i) {
    //         if (!Mesh::meshes[i]) {
    //             // Note: Requires access to original mesh data (positions, normals, indices)
    //             // For now, just set a placeholder
    //             Mesh::meshes[i] = new Mesh(*selectedMesh); // Assumes Mesh has a copy constructor
    //             break;
    //         }
    //     }
    // }
    // if (ImGui::IsItemHovered()) {
    //     ImGui::SetTooltip("Creates a copy of the selected mesh.");
    // }
    // ImGui::EndGroup();

    // // Prototype: Mesh Transform (Applied to Nodes Using This Mesh)
    // if (ImGui::CollapsingHeader("Mesh Transform")) {
    //     static glm::vec3 scale(1.0f);
    //     static glm::vec3 translation(0.0f);
    //     static glm::vec3 rotation(0.0f);
    //     ImGui::DragFloat3("Scale", glm::value_ptr(scale), 0.1f, 0.1f, 10.0f);
    //     ImGui::DragFloat3("Translate", glm::value_ptr(translation), 0.1f);
    //     ImGui::DragFloat3("Rotate (Yaw/Pitch/Roll)", glm::value_ptr(rotation), 1.0f, -180.0f, 180.0f);
    //     if (ImGui::Button("Apply to Nodes")) {
    //         // Apply transform to all nodes using this mesh
    //         auto applyTransform = [selectedMesh, scale, translation, rotation](SceneNode* node, auto& applyTransformRef) -> void {
    //             if (node->mesh == selectedMesh) {
    //                 node->Scale(scale / node->modalScale);
    //                 node->Translate(translation);
    //                 node->Rotate(rotation.x, glm::vec3(0, 1, 0));
    //                 node->Rotate(rotation.y, glm::vec3(1, 0, 0));
    //                 node->Rotate(rotation.z, glm::vec3(0, 0, 1));
    //             }
    //             for (int i = 0; i < node->childrenCount; ++i) {
    //                 applyTransformRef(node->children[i], applyTransformRef);
    //             }
    //         };
    //         applyTransform(SceneNode::getRootNode(), applyTransform);
    //         scale = glm::vec3(1.0f);
    //         translation = glm::vec3(0.0f);
    //         rotation = glm::vec3(0.0f);
    //     }
    // }

    // // Prototype: Mesh Import (Placeholder)
    // if (ImGui::CollapsingHeader("Mesh Import (Prototype)")) {
    //     static char meshFile[128] = "";
    //     ImGui::InputText("Mesh File Path", meshFile, IM_ARRAYSIZE(meshFile));
    //     if (ImGui::Button("Import Mesh")) {
    //         ImGui::OpenPopup("Import Status");
    //         // Placeholder: Actual import requires file I/O and mesh parsing
    //     }
    //     if (ImGui::BeginPopup("Import Status")) {
    //         ImGui::Text("Mesh import not implemented (prototype).");
    //         ImGui::EndPopup();
    //     }
    // }
// }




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

void WindowSDL::INodeOptions() {
    // Use dynamic sizing based on ImGui window width
    ImGui::BeginChild("object", ImVec2((width * RATIO), 0), 1|ImGuiChildFlags_AutoResizeY);
    
    if (!selectedNode) {
        ImGui::Text("No node selected.");
        ImGui::EndChild();
        return;
    }

    // Node Info
    if (ImGui::CollapsingHeader("Node Info", ImGuiTreeNodeFlags_DefaultOpen)) {
        ImGui::Text("Label: %s", selectedNode->label);
        ImGui::Text("ID: %d", selectedNode->id);
        ImGui::Text("Children: %d", selectedNode->childrenCount);
        ImGui::Text("Has Mesh: %s", selectedNode->mesh ? "Yes" : "No");
        if (selectedNode->mesh) {
            ImGui::Text("Mesh Vertices: %d", selectedNode->mesh->positionsCount);
            ImGui::Text("Mesh Indices: %d", selectedNode->mesh->indicesCount);
        }
        ImGui::Text("Parent: %s", selectedNode->parentNode ? selectedNode->parentNode->label : "None");
        ImGui::Checkbox("Selected (Render)", &selectedNode->selected);
    }

    // Transform Controls
    if (ImGui::CollapsingHeader("Transform")) {
        glm::vec3 scale = selectedNode->modalScale;
        if (ImGui::DragFloat3("Scale", glm::value_ptr(scale), 0.1f, 0.1f, 10.0f, "%.2f", ImGuiSliderFlags_Logarithmic)) {
            selectedNode->Scale(scale / selectedNode->modalScale); // Relative scaling
        }
        glm::vec3 translation(0.0f);
        if (ImGui::DragFloat3("Translate", glm::value_ptr(translation), 0.1f)) {
            selectedNode->Translate(translation);
        }
        glm::vec3 rotation(0.0f);
        if (ImGui::DragFloat3("Rotate (Yaw/Pitch/Roll)", glm::value_ptr(rotation), 1.0f, -180.0f, 180.0f)) {
            selectedNode->Rotate(rotation.x, glm::vec3(0, 1, 0)); // Yaw
            selectedNode->Rotate(rotation.y, glm::vec3(1, 0, 0)); // Pitch
            selectedNode->Rotate(rotation.z, glm::vec3(0, 0, 1)); // Roll
        }
        if (ImGui::Button("Reset Transform")) {
            selectedNode->modalScale = glm::vec3(1.0f);
            selectedNode->model = glm::mat4(1.0f);
        }
        if (ImGui::IsItemHovered()) {
            ImGui::SetTooltip("Resets scale and transform to identity.");
        }
    }

    // // Appearance
    // if (ImGui::CollapsingHeader("Appearance")) {
    //     glm::vec3 color = selectedNode->color;
    //     if (ImGui::ColorEdit3("Color", glm::value_ptr(color))) {
    //         selectedNode->SetColor(color);
    //     }
    //     // Mesh Assignment
    //     static int selectedMeshIdx = 0;
    //     std::vector<std::string> meshNames;
    //     std::vector<Mesh*> validMeshes;
    //     meshNames.push_back("None");
    //     validMeshes.push_back(nullptr);
    //     for (int i = 0; i < 20; ++i) { // Mesh::meshes size is 20
    //         if (Mesh::meshes[i]) {
    //             meshNames.push_back("Mesh " + std::to_string(i) + " (" + std::to_string(Mesh::meshes[i]->positionsCount) + " verts)");
    //             validMeshes.push_back(Mesh::meshes[i]);
    //         }
    //     }
    //     const char* comboPreview = selectedNode->mesh ? ("Mesh " + std::to_string(std::distance(Mesh::meshes, std::find(Mesh::meshes, Mesh::meshes + 20, selectedNode->mesh))) + " (" + std::to_string(selectedNode->mesh->positionsCount) + " verts)").c_str() : "None";
    //     if (ImGui::BeginCombo("Assign Mesh", comboPreview)) {
    //         for (int i = 0; i < meshNames.size(); ++i) {
    //             bool isSelected = (selectedMeshIdx == i);
    //             if (ImGui::Selectable(meshNames[i].c_str(), isSelected)) {
    //                 selectedMeshIdx = i;
    //                 selectedNode->mesh = validMeshes[i];
    //             }
    //             if (isSelected) ImGui::SetItemDefaultFocus();
    //         }
    //         ImGui::EndCombo();
    //     }
    // }

    // Node Management
    if (ImGui::CollapsingHeader("Node Management")) {
        static char childLabel[128] = "New Child";
        ImGui::InputText("Child Name", childLabel, IM_ARRAYSIZE(childLabel));
        if (ImGui::Button("Add Child Node") && (selectedNode->childrenCount < MAX_CHILDREN_COUNT)) {
            SceneNode* child = new SceneNode(childLabel, nullptr, selectedNode, glm::vec3(1.0f));
            strcpy(childLabel, "New Child"); // Reset input
        }
        if (ImGui::IsItemHovered()) {
            ImGui::SetTooltip("Adds a new child node to the selected node.");
        }
        if (ImGui::Button("Delete Node") && selectedNode != SceneNode::getRootNode()) {
            // Remove from parent's children
            if (selectedNode->parentNode) {
                for (int i = 0; i < selectedNode->parentNode->childrenCount; ++i) {
                    if (selectedNode->parentNode->children[i] == selectedNode) {
                        selectedNode->parentNode->children[i] = nullptr;
                        selectedNode->parentNode->childrenCount--;
                        for (int j = i; j < selectedNode->parentNode->childrenCount; ++j) {
                            selectedNode->parentNode->children[j] = selectedNode->parentNode->children[j + 1];
                            selectedNode->parentNode->children[j]->id = j;
                        }
                        break;
                    }
                }
                delete selectedNode;
                selectedNode = nullptr;
            }
        }
        if (ImGui::IsItemHovered()) {
            ImGui::SetTooltip("Deletes the selected node and its children (except root).");
        }
    }

    // // Prototype: Node Animation
    // if (ImGui::CollapsingHeader("Node Animation (Prototype)")) {
    //     static bool animate = false;
    //     static float animSpeed = 1.0f;
    //     static float animAmplitude = 1.0f;
    //     ImGui::Checkbox("Animate Position (Sin Wave)", &animate);
    //     ImGui::SliderFloat("Animation Speed", &animSpeed, 0.1f, 5.0f, "%.2f");
    //     ImGui::SliderFloat("Animation Amplitude", &animAmplitude, 0.1f, 5.0f, "%.2f");
    //     // Note: Requires update in SceneNode or WindowSDL to apply:
    //     selectedNode->Translate(glm::vec3(0, sin(0.001f * SDL_GetTicks() * animSpeed) * animAmplitude, 0));
    // }

    ImGui::EndChild();
}

void WindowSDL::IOpenglOptions() const {
    // Rendering Options
    if (ImGui::CollapsingHeader("Rendering Options", ImGuiTreeNodeFlags_DefaultOpen)) {
        static bool depthTest = true;
        if (ImGui::Checkbox("Depth Test", &depthTest)) {
            depthTest ? glEnable(GL_DEPTH_TEST) : glDisable(GL_DEPTH_TEST);
        }
        if (ImGui::IsItemHovered()) {
            ImGui::SetTooltip("Enables/disables depth testing for 3D rendering.");
        }

        static bool faceCulling = false;
        if (ImGui::Checkbox("Face Culling", &faceCulling)) {
            if (faceCulling) {
                glEnable(GL_CULL_FACE);
                glCullFace(GL_BACK);
            } else {
                glDisable(GL_CULL_FACE);
            }
        }
        if (ImGui::IsItemHovered()) {
            ImGui::SetTooltip("Enables/disables back-face culling.");
        }

        static bool wireframe = false;
        if (ImGui::Checkbox("Wireframe Mode", &wireframe)) {
            glPolygonMode(GL_FRONT_AND_BACK, wireframe ? GL_LINE : GL_FILL);
        }
        if (ImGui::IsItemHovered()) {
            ImGui::SetTooltip("Toggles wireframe rendering for all meshes.");
        }

        static bool blend = false;
        if (ImGui::Checkbox("Blending", &blend)) {
            if (blend) {
                glEnable(GL_BLEND);
                glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
            } else {
                glDisable(GL_BLEND);
            }
        }
        if (ImGui::IsItemHovered()) {
            ImGui::SetTooltip("Enables/disables alpha blending.");
        }
    }

    // Shader Selection
    if (ImGui::CollapsingHeader("Shader Settings")) {
        static int shaderIdx = Shader::inUse;
        const char* shaderNames[MAX_SHADER_COUNT];
        for (int i = 0; i < MAX_SHADER_COUNT; ++i) {
            if (!Shader::shaders[i])
            shaderNames[i] = "Shader " + char(i);
        }
        const char* comboPreview = shaderNames[shaderIdx];
        if (ImGui::BeginCombo("Select Shader", comboPreview)) {
            for (int i = 0; i < MAX_SHADER_COUNT; ++i) {
                bool isSelected = (Shader::inUse == i);
                if (!Shader::shaders[i] && ImGui::Selectable(shaderNames[i], isSelected)) {
                    shaderIdx = i;
                    Shader::Use(shaderIdx);
                }
                if (isSelected) ImGui::SetItemDefaultFocus();
            }
            ImGui::EndCombo();
        }
        if (ImGui::IsItemHovered()) {
            ImGui::SetTooltip("Selects the active shader for rendering.");
        }
    }

    // Visualization Options
    if (ImGui::CollapsingHeader("Visualization")) {
        static bool showNormals = false;
        ImGui::Checkbox("Show Normals (Prototype)", &showNormals);
        if (ImGui::IsItemHovered()) {
            ImGui::SetTooltip("Renders vertex normals as lines (requires shader support).");
        }
        // Note: Requires a debug shader to render normals as lines

        static bool showBoundingBox = false;
        ImGui::Checkbox("Show Bounding Box (Prototype)", &showBoundingBox);
        if (ImGui::IsItemHovered()) {
            ImGui::SetTooltip("Renders bounding boxes for meshes (requires mesh bounds).");
        }
        // Note: Requires mesh to store AABB and a debug rendering pass
    }

    // Debug Info
    if (ImGui::CollapsingHeader("OpenGL Debug")) {
        ImGui::Text("OpenGL Version: %s", glGetString(GL_VERSION));
        ImGui::Text("Vendor: %s", glGetString(GL_VENDOR));
        ImGui::Text("Renderer: %s", glGetString(GL_RENDERER));
        if (ImGui::Button("Check GL Errors")) {
            GLenum err;
            bool hasError = false;
            while ((err = glGetError()) != GL_NO_ERROR) {
                ImGui::OpenPopup("GL Error");
                hasError = true;
            }
            if (!hasError) ImGui::OpenPopup("No GL Errors");
        }
        if (ImGui::BeginPopup("GL Error")) {
            ImGui::Text("OpenGL Error: %d");
            ImGui::EndPopup();
        }
        if (ImGui::BeginPopup("No GL Errors")) {
            ImGui::Text("No OpenGL errors detected.");
            ImGui::EndPopup();
        }
    }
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
// void WindowSDL::ITest(){
//     // Define ratios and dimensions
//     const float panel_ratio = RATIO * 0.833f; // Each panel takes ~83.3% of RATIO to fit within control area
//     const float log_height = 120.0f; // Fixed height for log window
//     const float panel_width = width * panel_ratio; // Width for left and right panels
//     const float panel_height = height - log_height - 10; // Height for panels, leaving space for log

//     // Left Panel: Scene and Node Properties
//     ImGui::SetNextWindowSize(ImVec2(panel_width, panel_height));
//     ImGui::SetNextWindowPos(ImVec2((1 - RATIO) * width, 0));
//     ImGui::Begin("Scene & Node", nullptr, ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse);
//     if (ImGui::CollapsingHeader("Scene Overview", ImGuiTreeNodeFlags_DefaultOpen)) {
//         ISceneInfo();
//     }
//     if (selectedNode && ImGui::CollapsingHeader("Node Hierarchy", ImGuiTreeNodeFlags_DefaultOpen)) {
//         ImGui::Separator();
//         INodeTree(selectedNode, ImGuiTreeNodeFlags_SpanAvailWidth);
//     }
//     if (ImGui::CollapsingHeader("Node Properties", ImGuiTreeNodeFlags_DefaultOpen)) {
//         INodeOptions();
//     }
//     ImGui::End();

//     // Right Panel: Camera, OpenGL, Simulation, Graph, Mesh, and Colors
//     ImGui::SetNextWindowSize(ImVec2(panel_width, panel_height));
//     ImGui::SetNextWindowPos(ImVec2((1 - RATIO) * width + panel_width + 5, 0));
//     ImGui::Begin("Settings", nullptr, ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse);
//     if (ImGui::BeginTabBar("SettingsTabs", ImGuiTabBarFlags_FittingPolicyScroll)) {
//         if (ImGui::BeginTabItem("Camera")) {
//             ICameraOptions();
//             ImGui::EndTabItem();
//         }
//         if (ImGui::BeginTabItem("OpenGL")) {
//             IOpenglOptions();
//             ImGui::EndTabItem();
//         }
//         if (ImGui::BeginTabItem("Simulation")) {
//             ISimulationOptions();
//             ImGui::EndTabItem();
//         }
//         if (ImGui::BeginTabItem("Graph")) {
//             IGraph();
//             ImGui::EndTabItem();
//         }
//         if (ImGui::BeginTabItem("Mesh")) {
//             MeshOptions();
//             ImGui::EndTabItem();
//         }
//         if (ImGui::BeginTabItem("Colors")) {
//             IColorOptions();
//             ImGui::EndTabItem();
//         }
//         ImGui::EndTabBar();
//     }
//     ImGui::End();

//     // Bottom Panel: Log
//     ImGui::SetNextWindowSize(ImVec2(panel_width * 2 + 5, log_height));
//     ImGui::SetNextWindowPos(ImVec2((1 - RATIO) * width, height - log_height));
//     ImGui::Begin("Log", nullptr, ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_HorizontalScrollbar);
//     ILog();
//     ImGui::End();
// }
void WindowSDL::ITest(){
    // Calculate dynamic size based on content
    ImVec2 Size = ImVec2((width * RATIO) + 10, height - 10);
    ImVec2 Pos = ImVec2((1 - RATIO) * width - 10, 5);
    
    // Set window with auto-resize flags
    ImGui::SetNextWindowSize(Size, ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowPos(Pos, ImGuiCond_FirstUseEver);
    ImGui::Begin("Control Panel", nullptr, 
        ImGuiWindowFlags_NoTitleBar | 
        ImGuiWindowFlags_AlwaysAutoResize | 
        ImGuiWindowFlags_NoScrollbar);

    // Main container with dynamic sizing
    ImGui::BeginChild("NavAndContent", ImVec2(0, -200), 
        ImGuiChildFlags_AutoResizeX | ImGuiChildFlags_AutoResizeY);

    // Left navigation panel with fixed width
    const float nav_width = 100.0f;
    ImGui::BeginChild("Navigation", ImVec2(nav_width, 0), 
        ImGuiChildFlags_AutoResizeX | ImGuiChildFlags_AutoResizeY);
    static int current_section = 0;
    const char* sections[] = {"Scene", "Node", "Camera", "Mesh", "Simulation", "OpenGL"};
    int num_sections = IM_ARRAYSIZE(sections);
    
    // Calculate navigation height based on content
    float nav_height = num_sections * (ImGui::GetTextLineHeightWithSpacing() + 2.0f);
    ImGui::BeginChild("NavItems", ImVec2(nav_width, nav_height));
    for (int i = 0; i < num_sections; ++i) {
        ImGui::PushStyleVar(ImGuiStyleVar_SelectableTextAlign, ImVec2(0.0f, 0.5f));
        if (ImGui::Selectable(sections[i], current_section == i, 
            ImGuiSelectableFlags_SpanAllColumns)) {
            current_section = i;
        }
        ImGui::PopStyleVar();
    }
    ImGui::EndChild();
    ImGui::EndChild();

    ImGui::SameLine();

    // Content panel with dynamic sizing
    ImGui::BeginChild("Content", ImVec2(0, 0), 
        ImGuiChildFlags_AutoResizeX | ImGuiChildFlags_AutoResizeY);
    
    // Store content size for dynamic adjustment
    ImVec2 content_size = ImGui::GetContentRegionAvail();
    
    switch (current_section) {
        case 0: // Scene
            ImGui::BeginChild("SceneContent", ImVec2(content_size.x - 10, 0), 
                ImGuiChildFlags_AutoResizeY);
            ISceneInfo();
            if (selectedNode) {
                ImGui::Spacing();
                ImGui::Separator();
                ImGui::Text("Node Hierarchy");
                INodeTree(selectedNode, ImGuiTreeNodeFlags_SpanAvailWidth);
            }
            ImGui::Spacing();
            IColorOptions();
            ImGui::EndChild();
            break;
        case 1: // Node
            ImGui::BeginChild("NodeContent", ImVec2(content_size.x - 10, 0), 
                ImGuiChildFlags_AutoResizeY);
            INodeOptions();
            ImGui::EndChild();
            break;
        case 2: // Camera
            ImGui::BeginChild("CameraContent", ImVec2(content_size.x - 10, 0), 
                ImGuiChildFlags_AutoResizeY);
            ICameraOptions();
            ImGui::EndChild();
            break;
        case 3: // Mesh
            ImGui::BeginChild("MeshContent", ImVec2(content_size.x - 10, 0), 
                ImGuiChildFlags_AutoResizeY);
            MeshOptions();
            ImGui::EndChild();
            break;
        case 4: // Simulation
            ImGui::BeginChild("SimulationContent", ImVec2(content_size.x - 10, 0), 
                ImGuiChildFlags_AutoResizeY);
            ISimulationOptions();
            ImGui::EndChild();
            break;
        case 5: // OpenGL
            ImGui::BeginChild("OpenGLContent", ImVec2(content_size.x - 10, 0), 
                ImGuiChildFlags_AutoResizeY);
            IOpenglOptions();
            ImGui::EndChild();
            break;
        default:
            break;
    }
    ImGui::EndChild();

    ImGui::EndChild();

    // Separator and bottom panels
    ImGui::Separator();

    // Graph area with fixed height
    ImGui::BeginChild("GraphArea", ImVec2(0, 150), 
        ImGuiChildFlags_AutoResizeX);
    IGraph();
    ImGui::EndChild();

    ImGui::Separator();

    // Log area with fixed height
    ImGui::BeginChild("LogArea", ImVec2(0, 50), 
        ImGuiChildFlags_AutoResizeX);
    ImGui::Text("Log");
    ILog();
    ImGui::EndChild();

    ImGui::End();
}