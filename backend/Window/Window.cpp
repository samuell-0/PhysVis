
#include "Window/Window.h"
#include <sys/inotify.h>
WindowSDL::WindowSDL(bool full_screen): deltaTime(0.0f), MouseCaptured(false), Dragging(false), state(nullptr){
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD))
    {
        printf("Error: SDL_Init(): %s\n", SDL_GetError());
        std::exit(-1);
    }
    Uint32 flags = SDL_WINDOW_OPENGL | SDL_WINDOW_BORDERLESS; //SDL_WINDOW_RESIZABLE;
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
    ImPlot::CreateContext();
    auto& io = ImGui::GetIO(); (void)io;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;
    ImGui::StyleColorsDark();

    ImGui_ImplSDL3_InitForOpenGL(window, context);
    ImGui_ImplOpenGL3_Init("#version 460 core");

    glEnable(GL_MULTISAMPLE);// Smoothing of edges in rendered geometry
    glEnable(GL_DEPTH_TEST);// Visibility of overlapping 3D objects

    SDL_ShowWindow(window);
    bg_color = ImVec4(0, 0, 0, 1);
    SceneNode::boundWindow = this;
}
void WindowSDL::PollEvents(bool* quit) {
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
                if (state[SDL_SCANCODE_BACKSPACE] && SceneNode::selectedNode->parentNode) {
                    SceneNode::selectedNode = SceneNode::selectedNode->parentNode;
                }
                if (state[SDL_SCANCODE_ESCAPE]) {
                    *quit = true;
                    // close(inotifyFileDescriptor);// to break the wating in the blocking function "read" in "watch"
                }
                break;

            case SDL_EVENT_QUIT:
                *quit = true;
                break;

            case SDL_EVENT_MOUSE_BUTTON_DOWN:
                if (event.button.button == SDL_BUTTON_LEFT) {
                    Dragging = true;
                }
                break;

            case SDL_EVENT_MOUSE_BUTTON_UP:
                if (event.button.button == SDL_BUTTON_LEFT) Dragging = false;
                break;

            default:
                break;
        }
        if (!ImGui::GetIO().WantCaptureKeyboard) camera->ProcessEvent(event);
    }
}

void WindowSDL::RenderFrameBuffer() const{
    
    glBindFramebuffer(GL_FRAMEBUFFER, SceneNode::pickingFBO);
    glViewport(0, 0, width, height);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    Shader::Use(MAX_SHADER_COUNT - 1);
    // SceneNode::pickerShader->setmat4("transform", Camera::transform);
    int n;// for n being the index of the picker shader
    // Shader::shaders[n]->setmat4("transform", camera->transform);
    SceneNode::selectedNode->pDraw();
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

SceneNode* WindowSDL::ExtractNode(float x, float y) const {
    RenderFrameBuffer();
    glBindFramebuffer(GL_FRAMEBUFFER, SceneNode::pickingFBO);
    unsigned char pixel[3];
    glReadPixels(x, height - y, 1, 1, GL_RGB, GL_UNSIGNED_BYTE, pixel);
    int shaderIndex = SceneNode::DecodeColor(static_cast<int>(pixel[0]), static_cast<int>(pixel[1]), static_cast<int>(pixel[2]));
    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    if (shaderIndex > SceneNode::selectedNode->childrenCount){ // FIXME: Should be better than this. we should consider the background color also.
        return SceneNode::selectedNode;                  // Also this have a limit of 255*255*255 = 16 581 375 per parnt node. This implmentation by scene graphs is better than plane objects by the object capacity.
    }
    // std::cout << "this: " << SceneNode::selectedNode->label << " which: " << SceneNode::selectedNode->children[shaderIndex]->label << " color: " << static_cast<int>(pixel[0]) << static_cast<int>(pixel[1]) << static_cast<int>(pixel[2]) << std::endl;
    return SceneNode::selectedNode;//SceneNode::selectedNode->children[shaderIndex];
}
void WindowSDL::Render(){
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    if (SceneNode::root) SceneNode::root->Render();
    IInit();
    INavigationPanal();
    IRender();
    SDL_GL_SwapWindow(window);
}

WindowSDL::~WindowSDL() {
    Camera::Close();
    if (SceneNode::root) SceneNode::Close();
    Shader::Close();
    ImPlot::DestroyContext();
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
    ImGui::SetNextWindowSize(ImVec2(0, 0), ImGuiCond_FirstUseEver);
    // FIXME: Position should be made automatic
    ImGui::SetNextWindowPos(ImVec2(230, 0), ImGuiCond_FirstUseEver);
    ImGui::Begin("ISceneInfo", nullptr, 
        ImGuiWindowFlags_NoTitleBar | 
        ImGuiWindowFlags_AlwaysAutoResize | 
        ImGuiWindowFlags_NoBackground |
        ImGuiWindowFlags_NoScrollbar |
        ImGuiWindowFlags_NoMove
    );
    if (ImGui::IsMouseHoveringRect(ImGui::GetWindowPos(), ImVec2(ImGui::GetWindowPos().x + ImGui::GetWindowSize().x, ImGui::GetWindowPos().y + ImGui::GetWindowSize().y)))
        if (state[SDL_SCANCODE_LCTRL]) ImGui::SetWindowPos(ImVec2(ImGui::GetMousePos().x - ImGui::GetWindowWidth() / 2, ImGui::GetMousePos().y - ImGui::GetWindowHeight() / 2));
    if (SceneNode::root){
    // Node Info
        ImGui::Text("Label: %s", SceneNode::selectedNode->label);
        ImGui::Text("ID: %d", SceneNode::selectedNode->id);
        ImGui::Text("Children: %d", SceneNode::selectedNode->childrenCount);
        ImGui::Text("Has Mesh: %s", SceneNode::selectedNode->mesh ? "Yes" : "No");
        ImGui::Text("Scale: %.2f, %.2f, %.2f", 
                    SceneNode::selectedNode->localScale.x, 
                    SceneNode::selectedNode->localScale.y, 
                    SceneNode::selectedNode->localScale.z);
        if (SceneNode::selectedNode->mesh) {
            ImGui::Text("Mesh Vertices: %d", SceneNode::selectedNode->mesh->positionsCount);
            ImGui::Text("Mesh Indices: %d", SceneNode::selectedNode->mesh->indicesCount);
        }
    }
    ImGui::Separator();
    static bool animate = false;
    ImGui::Checkbox("inspect", &animate);
    if (animate){
        float d_teta = 0.01;
        glm::vec3 target_pos = SceneNode::selectedNode->localPos;
        glm::vec3 relative_camPos = camera->CamPos - target_pos;
        glm::mat4 rot = glm::rotate(
            glm::rotate(
                glm::rotate(glm::mat4(1.0f), d_teta, glm::vec3(0, 1, 0)),
                        d_teta, glm::vec3(0, 0, 1)),
                        d_teta, glm::vec3(1, 0, 0));

        glm::vec3 rotated = glm::vec3(rot * glm::vec4(relative_camPos, 1.0f));
        camera->CamPos = rotated + target_pos;
        camera->orientation = glm::normalize(glm::quat(rot) * camera->orientation);
        camera->UpdateOrientationVectors();
        // camera->_updateTransform();
        
    }
    ImGui::Separator();
    ImGui::Text("Selected Node: %s", SceneNode::selectedNode ? SceneNode::selectedNode->label : "None");
    
    static ImVec4 light_color = ImVec4(0, 0, 0, 1);

    if (ImGui::ColorEdit3("BG color", (float*)&bg_color)) glClearColor(bg_color.x, bg_color.y, bg_color.z, bg_color.w);
    ImGui::ColorEdit3("Light color", (float*)&light_color);
    ImGui::End();
}
void WindowSDL::ICameraOptions() {
    ImGui::SetNextWindowSize(ImVec2(0, 0), ImGuiCond_FirstUseEver);
    // FIXME: Position should be made automatic
    ImGui::SetNextWindowPos(ImVec2(230, 0), ImGuiCond_FirstUseEver);
    ImGui::Begin("ICameraOptions", nullptr, 
        ImGuiWindowFlags_NoTitleBar | 
        ImGuiWindowFlags_AlwaysAutoResize | 
        ImGuiWindowFlags_NoBackground |
        ImGuiWindowFlags_NoScrollbar |
        ImGuiWindowFlags_NoMove
    );
    if (ImGui::IsMouseHoveringRect(ImGui::GetWindowPos(), ImVec2(ImGui::GetWindowPos().x + ImGui::GetWindowSize().x, ImGui::GetWindowPos().y + ImGui::GetWindowSize().y)))
        if (state[SDL_SCANCODE_LCTRL]) ImGui::SetWindowPos(ImVec2(ImGui::GetMousePos().x - ImGui::GetWindowWidth() / 2, ImGui::GetMousePos().y - ImGui::GetWindowHeight() / 2));

    // Camera Selection
    static int item_current = 0;
    const char* items[] = { "Camera 1 (Default)", "Camera 2 (Overhead)", "Camera 3 (Side View)" };
    if (ImGui::Combo("##xx", &item_current, items, IM_ARRAYSIZE(items))) {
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
    ImGui::Text("Movement Sensitivity:");
    ImGui::SliderFloat("##xx##xx", &camera->movSensitivity, 0.5f, 10.0f, "%.2f");
    ImGui::Text("FOV:");
    ImGui::SliderFloat("##xx##xx##xx", &camera->fov, 10.0f, 170.0f, "%.1f"); // Expanded range for more flexibility
    ImGui::Checkbox("Clamp FOV", &camera->clampFov);
    if (camera->clampFov) {
        ImGui::Indent();
        ImGui::SliderFloat("Min FOV", &camera->minFov, 10.0f, camera->maxFov, "%.1f");
        ImGui::SliderFloat("Max FOV", &camera->maxFov, camera->minFov, 170.0f, "%.1f");
        ImGui::Unindent();
    }
    ImGui::Text("Aspect Ratio: %.2f (read-only)", camera->aspect); // Display current aspect
    ImGui::Separator();
    // Position and Orientation
    glm::vec3& pos = camera->CamPos;
    if (ImGui::DragFloat3("Position", glm::value_ptr(pos), 0.1f, -100.0f, 100.0f)); // glm::value_ptr is from #include <glm/gtc/type_ptr.hpp>

    glm::vec3 angles = glm::eulerAngles(camera->orientation);
    if (ImGui::SliderAngle("Yaw", &angles.y,  -89.0f, 89.0f, "%.2f°")){
        camera->orientation = glm::quat(angles);
        camera->UpdateOrientationVectors();
        // camera->_updateTransform();
    }
    if (ImGui::SliderAngle("Pitch", &angles.x, -179.0f, 180.f, "%.2f°")){
        camera->orientation = glm::quat(angles);
        camera->UpdateOrientationVectors();
        // camera->_updateTransform();
    }
    if (ImGui::SliderAngle("Roll", &angles.z, -179.0f, 180.f, "%.2f°")){
        camera->orientation = glm::quat(angles);
        camera->UpdateOrientationVectors();
        // camera->_updateTransform();
    }

    ImGui::Separator();

    ImGui::Separator();
    // Advanced Projection Options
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
    ImGui::Separator();
    // Movement Modes
    static bool flyMode = true;
    ImGui::Checkbox("Fly Mode:", &flyMode); // Prototype: In walk mode, constrain Y to ground level
    ImGui::Text("Mouse Sensitivity:");
    ImGui::SliderFloat("##xx##xx##xx##xx", &camera->mouSensitivity, 1.0f, 30.0f, "%.2f");
    ImGui::Separator();
    // Utility Buttons
    if (ImGui::Button("Reset", ImVec2(40, 20))) {
        camera->movSensitivity = 1.0f;
        camera->mouSensitivity = 10.0f;
        camera->fov = 45.0f;
        camera->clampFov = true;
        camera->minFov = 30.0f;
        camera->maxFov = 90.0f;
        camera->CamPos = glm::vec3(0.0f, 0.0f, 1.0f);
        camera->orientation = glm::quatLookAt(glm::vec3(0, 0, -1), glm::vec3(0, 1, 0));
        camera->UpdateOrientationVectors();
        item_current = 0;
    }
    ImGui::End();
}

void WindowSDL::MeshOptions(){
    ImGui::SetNextWindowSize(ImVec2(0, 0), ImGuiCond_FirstUseEver);
    // FIXME: Position should be made automatic
    ImGui::SetNextWindowPos(ImVec2(230, 0), ImGuiCond_FirstUseEver);
    ImGui::Begin("MeshOptions", nullptr, 
        ImGuiWindowFlags_NoTitleBar | 
        ImGuiWindowFlags_AlwaysAutoResize | 
        ImGuiWindowFlags_NoBackground |
        ImGuiWindowFlags_NoScrollbar |
        ImGuiWindowFlags_NoMove
    );
    if (ImGui::IsMouseHoveringRect(ImGui::GetWindowPos(), ImVec2(ImGui::GetWindowPos().x + ImGui::GetWindowSize().x, ImGui::GetWindowPos().y + ImGui::GetWindowSize().y)))
        if (state[SDL_SCANCODE_LCTRL]) ImGui::SetWindowPos(ImVec2(ImGui::GetMousePos().x - ImGui::GetWindowWidth() / 2, ImGui::GetMousePos().y - ImGui::GetWindowHeight() / 2));

    for(int i = 0; i < Mesh::meshCount; ++i){
        if (Mesh::meshes[i]){
            ImGui::Text("Mesh: %s (Verts: %d, Indices: %d)", Mesh::meshes[i]->meshName, Mesh::meshes[i]->positionsCount, Mesh::meshes[i]->indicesCount);
            ImGui::Selectable(Mesh::meshes[i]->meshName, SceneNode::selectedNode && SceneNode::selectedNode->mesh == Mesh::meshes[i]);
            if (ImGui::BeginDragDropSource()) {
                ImGui::SetDragDropPayload("Mesh", &Mesh::meshes[i], sizeof(Mesh*));
                ImGui::Text("Assign to node: %s", Mesh::meshes[i]->meshName);
                ImGui::EndDragDropSource();
            }
        }
    }
    ImGui::BeginChild("mesh info", ImVec2(0, 0), ImGuiChildFlags_AlwaysAutoResize | ImGuiChildFlags_AutoResizeX | ImGuiChildFlags_AutoResizeY);
    ImGui::Text("Here goes mesh info: ");
    static char meshFile[128] = "";
    ImGui::InputText("Mesh File Path", meshFile, IM_ARRAYSIZE(meshFile));
    if (ImGui::Button("Import Mesh")) {
        ImGui::OpenPopup("Import Status");
        // Placeholder: Actual import requires file I/O and mesh parsing
    }
    if (ImGui::BeginPopup("Import Status")) {
        ImGui::Text("Mesh import not implemented (prototype).");
        ImGui::EndPopup();
    }
    ImGui::EndChild();
    ImGui::End();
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
    // if (ImGui::Button("Assign to Selected Node", ImVec2(40, 20)) && SceneNode::selectedNode) {
    //     SceneNode::selectedNode->mesh = selectedMesh;
    // }
    // if (ImGui::Button("Delete Mesh", ImVec2(40, 20))) {
    //     // Prototype: Mark mesh for deletion
    //     delete Mesh::meshes[selectedMeshIdx];
    //     Mesh::meshes[selectedMeshIdx] = nullptr;
    //     selectedMeshIdx = 0;
    // }
    // if (ImGui::IsItemHovered()) {
    //     ImGui::SetTooltip("Deletes the mesh and removes it from the list.");
    // }
    // if (ImGui::Button("Duplicate Mesh", ImVec2(40, 20))) {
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
    // ImGui::EndGroup();

    // // Prototype: Mesh Transform (Applied to Nodes Using This Mesh)
    // if (ImGui::CollapsingHeader("Mesh Transform")) {
    //     static glm::vec3 scale(1.0f);
    //     static glm::vec3 translation(0.0f);
    //     static glm::vec3 rotation(0.0f);
    //     ImGui::DragFloat3("Scale", glm::value_ptr(scale), 0.1f, 0.1f, 10.0f);
    //     ImGui::DragFloat3("Translate", glm::value_ptr(translation), 0.1f);
    //     ImGui::DragFloat3("Rotate (Yaw/Pitch/Roll)", glm::value_ptr(rotation), 1.0f, -179.99f, 180.f);
    //     if (ImGui::Button("Apply to Nodes", ImVec2(40, 20))) {
    //         // Apply transform to all nodes using this mesh
    //         auto applyTransform = [selectedMesh, scale, translation, rotation](SceneNode* node, auto& applyTransformRef) -> void {
    //             if (node->mesh == selectedMesh) {
    //                 node->Scale(scale / node->localScale);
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
    //     if (ImGui::Button("Import Mesh", ImVec2(40, 20))) {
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
    ImGui::SetNextWindowSize(ImVec2(0, 0), ImGuiCond_FirstUseEver);
    // FIXME: Position should be made automatic
    ImGui::SetNextWindowPos(ImVec2(width - 250, 0), ImGuiCond_FirstUseEver);
    ImGui::Begin("ILog", nullptr, 
        ImGuiWindowFlags_NoTitleBar | 
        ImGuiWindowFlags_AlwaysAutoResize | 
        ImGuiWindowFlags_NoBackground |
        ImGuiWindowFlags_NoScrollbar |
        ImGuiWindowFlags_NoMove |
        ImGuiWindowFlags_NoSavedSettings
    );
    ImGui::BeginChild("log", ImVec2(250, 0), ImGuiChildFlags_AutoResizeY);
    ImGui::TextWrapped("every time we upload trasform matrix (or any other uniform really) to the gpu we have to make sure the right shder is bound I think this is inefficent and would like to do this uploading in the draw method of objects. for this I have to make a gobal glm::mat4 transform varable and update this in each iteration Bézier Curves");
    ImGui::EndChild();
    ImGui::End();
}

void WindowSDL::INodeOptions() {
    ImGui::SetNextWindowSize(ImVec2(0, 0), ImGuiCond_FirstUseEver);
    // FIXME: Position should be made automatic
    ImGui::SetNextWindowPos(ImVec2(230, 0), ImGuiCond_FirstUseEver);
    ImGui::Begin("INodeOptions", nullptr, 
        ImGuiWindowFlags_NoTitleBar | 
        ImGuiWindowFlags_AlwaysAutoResize | 
        ImGuiWindowFlags_NoBackground |
        ImGuiWindowFlags_NoScrollbar |
        ImGuiWindowFlags_NoMove
    );
    if (ImGui::IsMouseHoveringRect(ImGui::GetWindowPos(), ImVec2(ImGui::GetWindowPos().x + ImGui::GetWindowSize().x, ImGui::GetWindowPos().y + ImGui::GetWindowSize().y)))
        if (state[SDL_SCANCODE_LCTRL]) ImGui::SetWindowPos(ImVec2(ImGui::GetMousePos().x - ImGui::GetWindowWidth() / 2, ImGui::GetMousePos().y - ImGui::GetWindowHeight() / 2));

    // Use dynamic sizing based on ImGui window width
    ImGui::BeginChild("object", ImVec2((width * RATIO), 0), ImGuiChildFlags_AutoResizeY);
    
    if (!SceneNode::selectedNode) {
        ImGui::Text("No node.");
        ImGui::EndChild();
        return;
    }
    // Scene Hierarchy
    auto drawNode = [this](SceneNode* node, auto& drawNodeRef) -> void {
        if (!node) return;
        ImGuiTreeNodeFlags flags = ImGuiTreeNodeFlags_OpenOnArrow | ImGuiTreeNodeFlags_SpanTextWidth | ImGuiTreeNodeFlags_DefaultOpen;
        if (node == SceneNode::selectedNode) flags |= ImGuiTreeNodeFlags_Selected;
        if (node->childrenCount == 0) flags |= ImGuiTreeNodeFlags_Leaf;

        bool open = ImGui::TreeNodeEx(node->label, flags);
        if (ImGui::IsItemClicked()) {
            // node->show = !node->show;
            SceneNode::selectedNode = node;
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
                    if (draggedNode->parentNode) {
                    // Remove from old parent and rearrange
                    draggedNode->parentNode->children[draggedNode->id] = nullptr;
                    draggedNode->parentNode->childrenCount--;
                    uCompactArray(draggedNode->parentNode->children, draggedNode->parentNode->childrenCount);
                    }
                    // Add to new parent
                    node->AddChild(draggedNode);
                }
            }
            ImGui::EndDragDropTarget();
        }
        if (ImGui::BeginDragDropTarget()){
            if (const ImGuiPayload* payload = ImGui::AcceptDragDropPayload("Mesh")) {
                Mesh* draggedMesh = *(Mesh**)payload->Data;
                node->mesh = draggedMesh;
                std::cout << node->id << std::endl;
                (*SceneNode::frontBuffer)[node->id] = { node->mesh, node->worldTransform, node->color, node->shaderIndex };
                (*SceneNode::backBuffer )[node->id] = { node->mesh, node->worldTransform, node->color, node->shaderIndex };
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
    drawNode(SceneNode::root, drawNode);
    ImGui::Separator();
    static bool _show = true;
    if (ImGui::Checkbox("Show", &SceneNode::selectedNode->show)) SceneNode::selectedNode->_ChangeSelectedState(SceneNode::selectedNode->show);
    ImGui::Separator();
    if (ImGui::CollapsingHeader("Transforms")){
        // NOTE: Might want to do the traslation in the camera space. It is currently in the world space
        glm::vec3 worldPos = (SceneNode::selectedNode->parentNode) ? 
                                SceneNode::selectedNode->parentNode->GetTransform() * glm::vec4(SceneNode::selectedNode->localPos, 1.0f):
                                SceneNode::selectedNode->localPos;
        if (ImGui::DragFloat3("Translation", glm::value_ptr(worldPos), 0.01f, -FLT_MAX, FLT_MAX, "%.3f")){
            if (SceneNode::selectedNode->parentNode)
            SceneNode::selectedNode->localPos = glm::vec3(glm::inverse(SceneNode::selectedNode->parentNode->GetTransform()) * glm::vec4(worldPos, 1.0f));
            else
            SceneNode::selectedNode->localPos = worldPos;
        }
        glm::vec3 scale = SceneNode::selectedNode->localScale;
        // static float uni_scale = 1.0f;
        // If we want, but I thought it might not be worth it idk.
        float uni_scale = (SceneNode::selectedNode->localScale.x > SceneNode::selectedNode->localScale.y)     ?
                            ((SceneNode::selectedNode->localScale.x > SceneNode::selectedNode->localScale.z)  ?
                                SceneNode::selectedNode->localScale.x: SceneNode::selectedNode->localScale.z)
                            :((SceneNode::selectedNode->localScale.y > SceneNode::selectedNode->localScale.z) ?
                                SceneNode::selectedNode->localScale.y: SceneNode::selectedNode->localScale.z);
        if (ImGui::SliderFloat("Uniform Scale", &uni_scale, 0.00001f, 3.0f, "%.5f", ImGuiSliderFlags_Logarithmic))
            SceneNode::selectedNode->Scale(uni_scale);// NOTE: Not recurcive. 
        if (ImGui::DragFloat3("Scale", glm::value_ptr(scale), 0.0001f, 0.0001f, 5, "%.5f"))
            SceneNode::selectedNode->Scale(scale / SceneNode::selectedNode->localScale);
        glm::vec3 angles = glm::eulerAngles(SceneNode::selectedNode->localOrientation);
        if (ImGui::SliderAngle("Yaw", &angles.y, -89.0f, 89.0f, "%.2f°"))
            SceneNode::selectedNode->localOrientation = glm::quat(angles);
        if (ImGui::SliderAngle("Pitch", &angles.x, -179.0f, 180.f, "%.2f°"))
            SceneNode::selectedNode->localOrientation = glm::quat(angles);
        if (ImGui::SliderAngle("Roll", &angles.z, -179.0f, 180.f, "%.2f°"))
            SceneNode::selectedNode->localOrientation = glm::quat(angles);
    }
    if (SceneNode::selectedNode->mesh){
        glm::vec3 color = SceneNode::selectedNode->color;
        if (ImGui::ColorEdit3("Color", glm::value_ptr(color)))
            SceneNode::selectedNode->color = color;
    }   
    if (ImGui::Button("Reset Transform", ImVec2(40, 20))) {
        SceneNode::selectedNode->localPos = glm::vec3(0);
        SceneNode::selectedNode->localOrientation = glm::quat();
    }
    // if (ImGui::IsItemHovered())
    //     ImGui::SetTooltip("Resets scale and transform to identity.");
    ImGui::Separator();
    // // Appearance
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
    //     const char* comboPreview = SceneNode::selectedNode->mesh ? ("Mesh " + std::to_string(std::distance(Mesh::meshes, std::find(Mesh::meshes, Mesh::meshes + 20, SceneNode::selectedNode->mesh))) + " (" + std::to_string(SceneNode::selectedNode->mesh->positionsCount) + " verts)").c_str() : "None";
    //     if (ImGui::BeginCombo("Assign Mesh", comboPreview)) {
    //         for (int i = 0; i < meshNames.size(); ++i) {
    //             bool isSelected = (selectedMeshIdx == i);
    //             if (ImGui::Selectable(meshNames[i].c_str(), isSelected)) {
    //                 selectedMeshIdx = i;
    //                 SceneNode::selectedNode->mesh = validMeshes[i];
    //             }
    //             if (isSelected) ImGui::SetItemDefaultFocus();
    //         }
    //         ImGui::EndCombo();
    //     }

    // Node Management
    ImGui::Separator();
    static char childLabel[20];
    {
        unsigned int id = SceneNode::selectedNode->childrenCount;
        int i = 0;

        do{
            if( i > 18) break;
            childLabel[i++] = (id % 10) + '0';
            id /= 10;
        } while(id > 0);
        for (int j = 0; j < i / 2; ++j ){
            char temp = childLabel[j];
            childLabel[j] = childLabel[i - 1 - j];
            childLabel[i - 1 - j] = temp;
        }
    }
    ImGui::InputText("Child Name", childLabel, IM_ARRAYSIZE(childLabel));
    if (ImGui::Button("Add Child") && (SceneNode::selectedNode->childrenCount < MAX_CHILDREN_COUNT)) {
        // for (int i = 0; i < SceneNode::selectedNode->childrenCount; ++i)
        //     if (*childLabel == *SceneNode::selectedNode->label)
        //         break;
        //         // Something to the log, if we name it the same as any other sister node's label
        SceneNode* child = new(SceneNode::nodeFreelist.GetPlace()) SceneNode(childLabel);
    }
    ImGui::SameLine();
    if (ImGui::Button("Delete Node") && SceneNode::selectedNode != SceneNode::root) {
        // std::cout << SceneNode::selectedNode->id << std::endl;
        SceneNode::selectedNode->parentNode->children[SceneNode::selectedNode->id] = nullptr;// Assuming no deleting root(to be)
        SceneNode::selectedNode->parentNode->childrenCount--;
        uCompactArray(SceneNode::selectedNode->parentNode->children, MAX_CHILDREN_COUNT);
        // std::cout << SceneNode::selectedNode->parentNode->childrenCount << std::endl;
        // for (int i = 0; i < SceneNode::selectedNode->parentNode->childrenCount; ++i) if(SceneNode::selectedNode->parentNode->children[i]->label) std::cout << SceneNode::selectedNode->parentNode->children[i] << std::endl;
        // delete SceneNode::selectedNode;
        SceneNode::selectedNode->Delete();
        SceneNode::selectedNode = SceneNode::root;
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
    //     SceneNode::selectedNode->Translate(glm::vec3(0, sin(0.001f * SDL_GetTicks() * animSpeed) * animAmplitude, 0));
    // }

    ImGui::EndChild();
    ImGui::End();
}

void WindowSDL::IOpenglOptions() const {
    ImGui::SetNextWindowSize(ImVec2(0, 0), ImGuiCond_FirstUseEver);
    // FIXME: Position should be made automatic
    ImGui::SetNextWindowPos(ImVec2(230, 0), ImGuiCond_FirstUseEver);
    ImGui::Begin("IOpenglOptions", nullptr, 
        ImGuiWindowFlags_NoTitleBar | 
        ImGuiWindowFlags_AlwaysAutoResize | 
        ImGuiWindowFlags_NoBackground |
        ImGuiWindowFlags_NoScrollbar |
        ImGuiWindowFlags_NoMove
    );
    if (ImGui::IsMouseHoveringRect(ImGui::GetWindowPos(), ImVec2(ImGui::GetWindowPos().x + ImGui::GetWindowSize().x, ImGui::GetWindowPos().y + ImGui::GetWindowSize().y)))
        if (state[SDL_SCANCODE_LCTRL]) ImGui::SetWindowPos(ImVec2(ImGui::GetMousePos().x - ImGui::GetWindowWidth() / 2, ImGui::GetMousePos().y - ImGui::GetWindowHeight() / 2));
    ImGui::Separator();
    // Rendering Options
    static bool depthTest = true;
    if (ImGui::Checkbox("Depth Test", &depthTest)) {
        depthTest ? glEnable(GL_DEPTH_TEST) : glDisable(GL_DEPTH_TEST);
    }
    // if (ImGui::IsItemHovered()) {
    //     ImGui::SetTooltip("Enables/disables depth testing for 3D rendering.");
    // }

    static bool faceCulling = false;
    if (ImGui::Checkbox("Face Culling", &faceCulling)) {
        if (faceCulling) {
            glEnable(GL_CULL_FACE);
            glCullFace(GL_BACK);
        } else {
            glDisable(GL_CULL_FACE);
        }
    }
    // if (ImGui::IsItemHovered()) {
    //     ImGui::SetTooltip("Enables/disables back-face culling.");
    // }

    static bool wireframe = false;
    if (ImGui::Checkbox("Wireframe Mode", &wireframe)) {
        glPolygonMode(GL_FRONT_AND_BACK, wireframe ? GL_LINE : GL_FILL);
    }
    // if (ImGui::IsItemHovered()) {
    //     ImGui::SetTooltip("Toggles wireframe rendering for all meshes.");
    // }

    static bool blend = false;
    if (ImGui::Checkbox("Blending", &blend)) {
        if (blend) {
            glEnable(GL_BLEND);
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);//blending with the background
            // glBlendFunc(GL_ONE, GL_ONE_MINUS_SRC_ALPHA); // Alternative for additive blending
            // glBlendFunc(GL_SRC_ALPHA, GL_ONE); // Alternative for premultiplied
        } else {
            glDisable(GL_BLEND);
        }
    }
    // if (ImGui::IsItemHovered()) {
    //     ImGui::SetTooltip("Enables/disables alpha blending(blending with the background).");
    // }
    ImGui::Separator();
    // static bool vsync = true;
    // if (ImGui::Checkbox("VSync", &vsync)) {
    //     if (vsync) {
    //         SDL_GL_SetSwapInterval(1); // Enable VSync
    //     } else {
    //         SDL_GL_SetSwapInterval(0); // Disable VSync
    //     }
    // }
    // // if (ImGui::IsItemHovered()) {
    // //     ImGui::SetTooltip("Enables/disables vertical synchronization (VSync).
    // //     VSync synchronizes the frame rate with the monitor's refresh rate to prevent tearing.");
    // // }
    ImGui::Separator();
    if (ImGui::CollapsingHeader("Shader Options")) {
        static int lightIndex = 0;
        glm::vec3 lightColor;
        glm::vec3 lightPosition;
        float lightConstant;
        float lightLinear;
        float lightQuadratic;
        glGetUniformfv(Shader::shaders[Shader::inUse]->program, Shader::shaders[Shader::inUse]->LightColorLocs[lightIndex], glm::value_ptr(lightColor));
        glGetUniformfv(Shader::shaders[Shader::inUse]->program, Shader::shaders[Shader::inUse]->LightPosLocs[lightIndex], glm::value_ptr(lightPosition));
        glGetUniformfv(Shader::shaders[Shader::inUse]->program, Shader::shaders[Shader::inUse]->LightConstantLocs[lightIndex], &lightConstant);
        glGetUniformfv(Shader::shaders[Shader::inUse]->program, Shader::shaders[Shader::inUse]->LightLinearLocs[lightIndex], &lightLinear);
        glGetUniformfv(Shader::shaders[Shader::inUse]->program, Shader::shaders[Shader::inUse]->LightQuadraticLocs[lightIndex], &lightQuadratic);
        ImGui::Text("Light Settings");
        ImGui::InputInt("Light Index", &lightIndex);
        if (lightIndex < 0) lightIndex = 0;
        if (lightIndex >= MAX_LIGHT_COUNT) lightIndex = MAX_LIGHT_COUNT - 1;
        if (ImGui::ColorEdit3("Light Color", glm::value_ptr(lightColor))) {
            // Update light color in the shader
            glUniform3fv(Shader::shaders[Shader::inUse]->LightColorLocs[lightIndex], 1, glm::value_ptr(lightColor));
        }
        if (ImGui::DragFloat3("Light Position", glm::value_ptr(lightPosition), 0.01f, -FLT_MAX, FLT_MAX, "%.3f")) {
            // Update light position in the shader
            glUniform3fv(Shader::shaders[Shader::inUse]->LightPosLocs[lightIndex], 1, glm::value_ptr(lightPosition));
        }
        if (ImGui::DragFloat("Light Constant", &lightConstant, 0.01f, 0.0f, 10.0f, "%.2f")) {
            // Update light constant in the shader
            glUniform1f(Shader::shaders[Shader::inUse]->LightConstantLocs[lightIndex], lightConstant);
        }
        if (ImGui::DragFloat("Light Linear", &lightLinear, 0.01f, 0.0f, 10.0f, "%.2f")) {
            // Update light linear attenuation in the shader
            glUniform1f(Shader::shaders[Shader::inUse]->LightLinearLocs[lightIndex], lightLinear);
        }
        if (ImGui::DragFloat("Light Quadratic", &lightQuadratic, 0.01f, 0.0f, 10.0f, "%.2f")) {
            // Update light quadratic attenuation in the shader
            glUniform1f(Shader::shaders[Shader::inUse]->LightQuadraticLocs[lightIndex], lightQuadratic);
        }
    }

    ImGui::Separator();
    // Shader Selection
    static int shaderIdx = Shader::inUse;
    const char* shaderNames[MAX_SHADER_COUNT];
    for (int i = 0; i < MAX_SHADER_COUNT; ++i) {
        if (Shader::shaders[i])
        shaderNames[i] = Shader::shaders[i]->label;
    }
    const char* comboPreview = shaderNames[shaderIdx];
    if (ImGui::BeginCombo("##xx", comboPreview)) {
        for (int i = 0; i < MAX_SHADER_COUNT; ++i) {
            bool isSelected = (Shader::inUse == i);
            if (Shader::shaders[i] && ImGui::Selectable(shaderNames[i], isSelected, ImGuiSelectableFlags_None)) {
                shaderIdx = i;
                Shader::Use(shaderIdx);
            }
            if (isSelected) ImGui::SetItemDefaultFocus();
        }
        ImGui::EndCombo();
    }
    if (ImGui::Button("Reload Shader")) {
        if (Shader::shaders[shaderIdx]) {
            Shader::shaders[shaderIdx]->Reload();
            Shader::Use(shaderIdx);
        }
    }
    // static bool autoUpdate = false;
    ImGui::Checkbox("Auto Reload", &Shader::autoReload);
    ImGui::Separator();

    // Visualization Options
        static bool showNormals = false;
        ImGui::Checkbox("Show Normals (Prototype)", &showNormals);
        // if (ImGui::IsItemHovered()) {
        //     ImGui::SetTooltip("Renders vertex normals as lines (requires shader support).");
        // }
        // Note: Requires a debug shader to render normals as lines

        static bool showBoundingBox = false;
        ImGui::Checkbox("Show Bounding Box (Prototype)", &showBoundingBox);
        // if (ImGui::IsItemHovered()) {
        //     ImGui::SetTooltip("Renders bounding boxes for meshes (requires mesh bounds).");
        // }
        // Note: Requires mesh to store AABB and a debug rendering pass
    ImGui::Separator();

    // Debug Info
        ImGui::Text("OpenGL Version: %s", glGetString(GL_VERSION));
        ImGui::Text("Vendor: %s", glGetString(GL_VENDOR));
        ImGui::Text("Renderer: %s", glGetString(GL_RENDERER));
        if (ImGui::Button("Check GL Errors", ImVec2(40, 20))) {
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
    
    ImGui::End();
}
void WindowSDL::ISimulationOptions(){
    ImGui::SetNextWindowSize(ImVec2(0, 0), ImGuiCond_FirstUseEver);
    // FIXME: Position should be made automatic
    ImGui::SetNextWindowPos(ImVec2(230, 0), ImGuiCond_FirstUseEver);
    ImGui::Begin("ISimulationOptions", nullptr, 
        ImGuiWindowFlags_NoTitleBar | 
        ImGuiWindowFlags_AlwaysAutoResize | 
        ImGuiWindowFlags_NoBackground |
        ImGuiWindowFlags_NoScrollbar |
        ImGuiWindowFlags_NoMove
    );
    if (ImGui::IsMouseHoveringRect(ImGui::GetWindowPos(), ImVec2(ImGui::GetWindowPos().x + ImGui::GetWindowSize().x, ImGui::GetWindowPos().y + ImGui::GetWindowSize().y)))
        if (state[SDL_SCANCODE_LCTRL]) ImGui::SetWindowPos(ImVec2(ImGui::GetMousePos().x - ImGui::GetWindowWidth() / 2, ImGui::GetMousePos().y - ImGui::GetWindowHeight() / 2));

    ImGui::BeginChild("simulation", ImVec2(0, 0), ImGuiChildFlags_AlwaysAutoResize | ImGuiChildFlags_AutoResizeX | ImGuiChildFlags_AutoResizeY);
    static bool on = false;
    static float dt = 1;
    static const char* mes = "Play";

    ImGui::SliderFloat("dt", &dt, 0.0f, 1.0f); 
    
    if (ImGui::Button(mes, ImVec2(40, 20))){
        on = !on;
        if (on) mes = "Stop";
        else mes = "Play";
        }
    ImGui::Button("Load", ImVec2(40, 20)); ImGui::SameLine(((width * RATIO)+30)/2, 1);
    ImGui::Button("Save", ImVec2(40, 20));
    ImGui::EndChild();
    ImGui::End();
}
void WindowSDL::IGraph(){
    ImGui::SetNextWindowSize(ImVec2(0, 0), ImGuiCond_FirstUseEver);
    // FIXME: Position should be made automatic
    ImGui::SetNextWindowPos(ImVec2(0, 0), ImGuiCond_FirstUseEver);
    ImGui::Begin("IGraph", nullptr, 
        ImGuiWindowFlags_NoTitleBar | 
        ImGuiWindowFlags_AlwaysAutoResize | 
        ImGuiWindowFlags_NoBackground |
        ImGuiWindowFlags_NoScrollbar 
        | ImGuiWindowFlags_NoMove
    );
    //Fixed graph
    // if (ImGui::IsMouseHoveringRect(ImGui::GetWindowPos(), ImVec2(ImGui::GetWindowPos().x + ImGui::GetWindowSize().x, ImGui::GetWindowPos().y + ImGui::GetWindowSize().y)))
    //     if (state[SDL_SCANCODE_LCTRL]) ImGui::SetWindowPos(ImVec2(ImGui::GetMousePos().x - ImGui::GetWindowWidth() / 2, ImGui::GetMousePos().y - ImGui::GetWindowHeight() / 2));

    ImGui::BeginChild("Graphs", ImVec2(0, 0), ImGuiChildFlags_Border | ImGuiChildFlags_AlwaysAutoResize | ImGuiChildFlags_AutoResizeX | ImGuiChildFlags_AutoResizeY);
    ImGui::BeginChild("Performance Graphs", ImVec2(0, 0), ImGuiChildFlags_Border | ImGuiChildFlags_AlwaysAutoResize | ImGuiChildFlags_AutoResizeX | ImGuiChildFlags_AutoResizeY);
    
    if (ImGui::CollapsingHeader("Performance Metrics", ImGuiTreeNodeFlags_DefaultOpen)){
    static float frameTimes[100] = {0};
    static int frameIndex = 0;
    frameTimes[frameIndex % 100] = ImGui::GetIO().DeltaTime * 1000.0f; // ms
    frameIndex++;
    ImGui::PlotLines("##xx", frameTimes, 100, frameIndex % 100, NULL, 0.0f, 50.0f, ImVec2(180, 60));
    }

    ImGui::Separator();

    if (ImGui::CollapsingHeader("Performance Metrics2", ImGuiTreeNodeFlags_DefaultOpen)){
    static float frameTimes[100] = {0};
    static int frameIndex = 0;
    frameTimes[frameIndex % 100] = ImGui::GetIO().DeltaTime * 1000.0f; // ms
    frameIndex++;
    ImGui::PlotLines("##xx##xx", frameTimes, 100, frameIndex % 100, NULL, 0.0f, 50.0f, ImVec2(180, 60));
    }
    
    ImGui::EndChild();

    ImGui::BeginChild("Graphs", ImVec2(0, 0), ImGuiChildFlags_Border | ImGuiChildFlags_AlwaysAutoResize | ImGuiChildFlags_AutoResizeX | ImGuiChildFlags_AutoResizeY);
    ImGui::Text("FPS: %.1f(%.2f ms/f)", ImGui::GetIO().Framerate, 1000.0f / ImGui::GetIO().Framerate);
    ImGui::EndChild();

    ImGui::EndChild();
    ImGui::End();
}

// void WindowSDL::IGraph() {
//     ImGui::BeginChild("Performance Graphs", ImVec2(0, 0), ImGuiChildFlags_Border | ImGuiChildFlags_AlwaysAutoResize | ImGuiChildFlags_AutoResizeX | ImGuiChildFlags_AutoResizeY);

//     // Configuration
//     const int BUFFER_SIZE = 100; // Fixed buffer size
//     static float frameTimes[100] = {0};
//     static float drawCalls[100] = {0};
//     static float vertexCounts[100] = {0};
//     static float camPosX[100] = {0};
//     static float camPosY[100] = {0};
//     static float camPosZ[100] = {0};
//     static float timeStamps[100] = {0}; // Changed to float to match data arrays
//     static int frameIndex = 0;
//     static float currentTime = 0.0f;
//     static float timeWindow = 10.0f; // Seconds of history
//     static bool showFrameTime = true;
//     static bool showDrawCalls = true;
//     static bool showVertexCount = true;
//     static bool showCameraPos = false;
//     static bool alertHighFrameTime = false;
//     static bool pausePlot = false; // Prototype: Pause data collection
//     static bool showCameraSpeed = false; // Prototype: Track camera movement speed

//     // Update data (unless paused)
//     if (!pausePlot) {
//         frameTimes[frameIndex % BUFFER_SIZE] = ImGui::GetIO().DeltaTime * 1000.0f; // ms
//         timeStamps[frameIndex % BUFFER_SIZE] = currentTime;
//         currentTime += ImGui::GetIO().DeltaTime;

//         // Count draw calls and vertices
//         int drawCallCount = 0;
//         int vertexCount = 0;
//         auto countDraws = [&drawCallCount, &vertexCount](SceneNode* node, auto& countDrawsRef) -> void {
//             if (!node) return;
//             if (node->show && node->mesh) {
//                 drawCallCount++;
//                 vertexCount += node->mesh->positionsCount;
//             }
//             for (int i = 0; i < node->childrenCount; ++i) {
//                 countDrawsRef(node->children[i], countDrawsRef);
//             }
//         };
//         // countDraws(SceneNode::getRootNode(), countDraws);
//         // drawCalls[frameIndex % BUFFER_SIZE] = static_cast<float>(drawCallCount);
//         // vertexCounts[frameIndex % BUFFER_SIZE] = static_cast<float>(vertexCount);

//     }

//     // Performance alert
//     if (alertHighFrameTime && frameTimes[(frameIndex - 1) % BUFFER_SIZE] > 33.3f) {
//         ImGui::OpenPopup("Performance Alert");
//     }
//     if (ImGui::BeginPopup("Performance Alert")) {
//         ImGui::Text("High frame time: %.2f ms (%.1f FPS)", frameTimes[(frameIndex - 1) % BUFFER_SIZE], 1000.0f / frameTimes[(frameIndex - 1) % BUFFER_SIZE]);
//         ImGui::EndPopup();
//     }

//     // Plot Settings
//     if (ImGui::CollapsingHeader("Plot Settings")) {
//         ImGui::SliderFloat("Time Window (s)", &timeWindow, 1.0f, 60.0f, "%.1f");
//         ImGui::Checkbox("Show Frame Time", &showFrameTime);
//         // ImGui::Checkbox("Show Draw Calls", &showDrawCalls);
//         ImGui::Checkbox("Show Vertex Count", &showVertexCount);
//         // ImGui::Checkbox("Show Camera Position", &showCameraPos);
//         // ImGui::Checkbox("Show Camera Speed", &showCameraSpeed);
//         ImGui::Checkbox("Alert High Frame Time", &alertHighFrameTime);
//         if (ImGui::IsItemHovered()) {
//             ImGui::SetTooltip("Shows a popup if frame time exceeds 33.3 ms (~30 FPS).");
//         }
//         ImGui::Checkbox("Pause Plot", &pausePlot);
//         if (ImGui::IsItemHovered()) {
//             ImGui::SetTooltip("Pauses data collection for the plots.");
//         }
//         if (ImGui::Button("Reset Data")) {
//             currentTime = 0.0f;
//             frameIndex = 0;
//             std::memset(frameTimes, 0, sizeof(frameTimes));
//             std::memset(drawCalls, 0, sizeof(drawCalls));
//             std::memset(vertexCounts, 0, sizeof(vertexCounts));
//             std::memset(camPosX, 0, sizeof(camPosX));
//             std::memset(camPosY, 0, sizeof(camPosY));
//             std::memset(camPosZ, 0, sizeof(camPosZ));
//             std::memset(timeStamps, 0, sizeof(timeStamps));
//         }
//         if (ImGui::IsItemHovered()) {
//             ImGui::SetTooltip("Resets all plot data and time to zero.");
//         }
//     }

//     // Performance Plot
//     if (ImGui::CollapsingHeader("Performance Metrics", ImGuiTreeNodeFlags_DefaultOpen)) {
//         if (ImPlot::BeginPlot("Performance Metrics Plot", ImVec2(-1, 200))) {
//             ImPlot::SetupAxes("Time (s)", "Value", ImPlotAxisFlags_AutoFit, ImPlotAxisFlags_AutoFit);
//             ImPlot::SetupAxisLimits(ImAxis_X1, currentTime - timeWindow, currentTime, ImGuiCond_Always);
//             if (showFrameTime) {
//                 ImPlot::SetNextLineStyle(ImVec4(0.0f, 0.8f, 0.0f, 1.0f)); // Green
//                 ImPlot::PlotLine("Frame Time (ms)", timeStamps, frameTimes, BUFFER_SIZE, frameIndex % BUFFER_SIZE, 0, sizeof(float));
//             }
//             // if (showDrawCalls) {
//             //     ImPlot::SetNextLineStyle(ImVec4(0.8f, 0.0f, 0.0f, 1.0f)); // Red
//             //     ImPlot::PlotLine("Draw Calls", timeStamps, drawCalls, BUFFER_SIZE, frameIndex % BUFFER_SIZE, 0, sizeof(float));
//             // }
//             if (showVertexCount) {
//                 ImPlot::SetNextLineStyle(ImVec4(0.0f, 0.0f, 0.8f, 1.0f)); // Blue
//                 ImPlot::PlotLine("Vertex Count", timeStamps, vertexCounts, BUFFER_SIZE, frameIndex % BUFFER_SIZE, 0, sizeof(float));
//             }
//             // if (showCameraSpeed) {
//             //     ImPlot::SetNextLineStyle(ImVec4(1.0f, 0.5f, 0.0f, 1.0f)); // Orange
//             //     ImPlot::PlotLine("Camera Speed (units/s)", timeStamps, camSpeed, BUFFER_SIZE, frameIndex % BUFFER_SIZE, 0, sizeof(float));
//             // }
//             ImPlot::EndPlot();
//         }
//         // Prototype: Frame Time Heatmap
//         if (ImPlot::BeginPlot("Frame Time Heatmap", ImVec2(-1, 100))) {
//             ImPlot::SetupAxes("Time (s)", "Frame", ImPlotAxisFlags_AutoFit, ImPlotAxisFlags_Lock);
//             ImPlot::SetupAxisLimits(ImAxis_X1, currentTime - timeWindow, currentTime, ImGuiCond_Always);
//             ImPlot::SetupAxisLimits(ImAxis_Y1, 0, 1);
//             ImPlot::PlotHeatmap("Heatmap", frameTimes, 1, BUFFER_SIZE, 0.0, 50.0, nullptr, ImPlotPoint(currentTime - timeWindow, 0), ImPlotPoint(currentTime, 1));
//             ImPlot::EndPlot();
//         }
//     }

//     // Camera Position Plot
//     if (showCameraPos && ImGui::CollapsingHeader("Camera Position")) {
//         if (ImPlot::BeginPlot("Camera Position (3D)", ImVec2(-1, 200))) {
//             ImPlot::SetupAxes("Time (s)", "Position", ImPlotAxisFlags_AutoFit, ImPlotAxisFlags_AutoFit);
//             ImPlot::SetupAxisLimits(ImAxis_X1, currentTime - timeWindow, currentTime, ImGuiCond_Always);
//             ImPlot::SetNextLineStyle(ImVec4(1.0f, 0.0f, 0.0f, 1.0f)); // Red
//             ImPlot::PlotLine("X", timeStamps, camPosX, BUFFER_SIZE, frameIndex % BUFFER_SIZE, 0, sizeof(float));
//             ImPlot::SetNextLineStyle(ImVec4(0.0f, 1.0f, 0.0f, 1.0f)); // Green
//             ImPlot::PlotLine("Y", timeStamps, camPosY, BUFFER_SIZE, frameIndex % BUFFER_SIZE, 0, sizeof(float));
//             ImPlot::SetNextLineStyle(ImVec4(0.0f, 0.0f, 1.0f, 1.0f)); // Blue
//             ImPlot::PlotLine("Z", timeStamps, camPosZ, BUFFER_SIZE, frameIndex % BUFFER_SIZE, 0, sizeof(float));
//             ImPlot::EndPlot();
//         }
//         // Prototype: 2D Camera Path (XY projection)
//         if (ImPlot::BeginPlot("Camera Path (XY)", ImVec2(-1, 200))) {
//             ImPlot::SetupAxes("X", "Y", ImPlotAxisFlags_AutoFit, ImPlotAxisFlags_AutoFit);
//             ImPlot::SetNextLineStyle(ImVec4(1.0f, 1.0f, 0.0f, 1.0f)); // Yellow
//             ImPlot::PlotLine("Path", camPosX, camPosY, BUFFER_SIZE, frameIndex % BUFFER_SIZE, 0, sizeof(float));
//             ImPlot::EndPlot();
//         }
//     }

//     // // Prototype: Export Data to CSV
//     // if (ImGui::CollapsingHeader("Data Export (Prototype)")) {
//     //     static char filename[128] = "performance_data.csv";
//     //     ImGui::InputText("CSV Filename", filename, sizeof(filename));
//     //     if (ImGui::Button("Export Data")) {
//     //         std::ofstream file(filename);
//     //         file << "Time (s),Frame Time (ms),Draw Calls,Vertex Count,Camera X,Camera Y,Camera Z,Camera Speed\n";
//     //         for (int i = 0; i < BUFFER_SIZE; ++i) {
//     //             int idx = (frameIndex + i) % BUFFER_SIZE;
//     //             file << timeStamps[idx] << "," << frameTimes[idx] << "," << drawCalls[idx] << ","
//     //                  << vertexCounts[idx] << "," << camPosX[idx] << "," << camPosY[idx] << "," << camPosZ[idx] << ","
//     //                  << camSpeed[idx] << "\n";
//     //         }
//     //         file.close();
//     //         ImGui::OpenPopup("Export Status");
//     //     }
//     //     if (ImGui::BeginPopup("Export Status")) {
//     //         ImGui::Text("Data exported to %s", filename);
//     //         ImGui::EndPopup();
//     //     }
//     // }

//     // Text Summary
//     ImGui::Text("FPS: %.1f (Frame Time: %.2f ms)", ImGui::GetIO().Framerate, 1000.0f / ImGui::GetIO().Framerate);
//     // ImGui::Text("Draw Calls: %d", drawCallCount);
//     // ImGui::Text("Vertex Count: %d", vertexCount);
//     // if (camera) {
//     //     ImGui::Text("Camera Pos: (%.2f, %.2f, %.2f)", camera->CamPos.x, camera->CamPos.y, camera->CamPos.z);
//     //     ImGui::Text("Camera Speed: %.2f units/s", camSpeed[(frameIndex - 1) % BUFFER_SIZE]);
//     // }

//     ImGui::EndChild();
// }

void WindowSDL::INavigationPanal(){
    ImGui::SetNextWindowSize(ImVec2(0, 0), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowPos(ImVec2(0, 300), ImGuiCond_FirstUseEver);
    ImGui::Begin("INavigationPanal", nullptr,
        ImGuiWindowFlags_NoTitleBar | 
        ImGuiWindowFlags_AlwaysAutoResize | 
        ImGuiWindowFlags_NoBackground |
        ImGuiWindowFlags_NoScrollbar |
        ImGuiWindowFlags_NoMove
    );
    // NOTE: meh...
    // if (ImGui::IsMouseHoveringRect(ImGui::GetWindowPos(), ImVec2(ImGui::GetWindowPos().x + ImGui::GetWindowSize().x, ImGui::GetWindowPos().y + ImGui::GetWindowSize().y)))
    //     if (state[SDL_SCANCODE_LCTRL]) ImGui::SetWindowPos(ImVec2(ImGui::GetMousePos().x - ImGui::GetWindowWidth() / 2, ImGui::GetMousePos().y - ImGui::GetWindowHeight() / 2));
    ImGui::BeginGroup();
    ImGui::BeginChild("Navigation", ImVec2(0, 0), ImGuiChildFlags_Border | ImGuiChildFlags_AlwaysAutoResize | ImGuiChildFlags_AutoResizeX|ImGuiChildFlags_AutoResizeY);
    const char* sections[] = {"Scene", "Node", "Camera", "Mesh", "Simulation", "OpenGL"};
    const int num_sections = IM_ARRAYSIZE(sections);
    static bool show[num_sections] = { false, false, false, false, false, false };
    for (int i = 0; i < num_sections; ++i) {
        ImGui::PushStyleVar(ImGuiStyleVar_SelectableTextAlign, ImVec2(0.0f, 0.5f));
        if (ImGui::Selectable(sections[i], show[i] ))
            show[i] = (show[i]) ? false: true;
        if (state[SDL_SCANCODE_N])
            for(bool& b: show)
                b = false;
        ImGui::PopStyleVar();
    }
    if(show[0]) // Scene
        ISceneInfo();
    if(show[1]) // Node
        INodeOptions();
    if(show[2]) // Camera
        ICameraOptions();
    if(show[3]) // Mesh
        MeshOptions();
    if(show[4]) // Simulation
        ISimulationOptions();
    if(show[5]) // OpenGL
        IOpenglOptions();
    IGraph();
    ILog();
    ImGui::EndChild();
    ImGui::EndGroup();
    ImGui::End();
}

