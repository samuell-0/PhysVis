// #include <imgui.h>
// #include <glm/glm.hpp>
// #include <glm/gtc/matrix_transform.hpp>
// #include <glm/gtc/type_ptr.hpp>
// #include "WindowSDL.h"
// #include "Mesh.h"
// #include "SceneNode.h"
// #include <string>
// #include <vector>

// // Ensure GLM experimental features are enabled
// #ifndef GLM_ENABLE_EXPERIMENTAL
// #define GLM_ENABLE_EXPERIMENTAL
// #endif

// void WindowSDL::ISceneInfo() const {
//     // Scene Overview
//     if (ImGui::CollapsingHeader("Scene Overview", ImGuiTreeNodeFlags_DefaultOpen)) {
//         ImGui::Text("FPS: %.1f (Frame Time: %.2f ms)", ImGui::GetIO().Framerate, 1000.0f / ImGui::GetIO().Framerate);
//         ImGui::Text("Window Size: %d x %d", GetWidth(), GetHeight());
//         ImGui::Text("Selected Node: %s", selectedNode ? selectedNode->label : "None");

//         // Scene stats
//         int totalNodes = 0;
//         int totalMeshes = 0;
//         auto countNodes = [](SceneNode* node, int& nodes, int& meshes, auto& countNodesRef) -> void {
//             if (!node) return;
//             nodes++;
//             if (node->mesh) meshes++;
//             for (int i = 0; i < node->childrenCount; ++i) {
//                 countNodesRef(node->children[i], nodes, meshes, countNodesRef);
//             }
//         };
//         countNodes(SceneNode::getRootNode(), totalNodes, totalMeshes, countNodes);
//         ImGui::Text("Total Nodes: %d", totalNodes);
//         ImGui::Text("Total Meshes: %d", totalMeshes);

//         // Prototype: Toggle wireframe mode
//         static bool wireframe = false;
//         if (ImGui::Checkbox("Wireframe Mode", &wireframe)) {
//             glPolygonMode(GL_FRONT_AND_BACK, wireframe ? GL_LINE : GL_FILL);
//         }
//         if (ImGui::IsItemHovered()) {
//             ImGui::SetTooltip("Toggles wireframe rendering for all meshes.");
//         }
//     }

//     // Scene Hierarchy
//     if (ImGui::CollapsingHeader("Scene Hierarchy")) {
//         auto drawNode = [this](SceneNode* node, auto& drawNodeRef) -> void {
//             if (!node) return;
//             ImGuiTreeNodeFlags flags = ImGuiTreeNodeFlags_OpenOnArrow;
//             if (node == selectedNode) flags |= ImGuiTreeNodeFlags_Selected;
//             if (node->childrenCount == 0) flags |= ImGuiTreeNodeFlags_Leaf;

//             bool open = ImGui::TreeNodeEx(node->label, flags);
//             if (ImGui::IsItemClicked()) {
//                 selectedNode = node; // Update selected node
//             }
//             // Prototype: Drag-and-drop to reparent
//             if (ImGui::BeginDragDropSource()) {
//                 ImGui::SetDragDropPayload("SceneNode", &node, sizeof(SceneNode*));
//                 ImGui::Text("Reparent node: %s", node->label);
//                 ImGui::EndDragDropSource();
//             }
//             if (ImGui::BeginDragDropTarget()) {
//                 if (const ImGuiPayload* payload = ImGui::AcceptDragDropPayload("SceneNode")) {
//                     SceneNode* draggedNode = *(SceneNode**)payload->Data;
//                     if (draggedNode != node && draggedNode->parentNode != node) {
//                         // Remove from old parent
//                         if (draggedNode->parentNode) {
//                             for (int i = 0; i < draggedNode->parentNode->childrenCount; ++i) {
//                                 if (draggedNode->parentNode->children[i] == draggedNode) {
//                                     draggedNode->parentNode->children[i] = nullptr;
//                                     draggedNode->parentNode->childrenCount--;
//                                     for (int j = i; j < draggedNode->parentNode->childrenCount; ++j) {
//                                         draggedNode->parentNode->children[j] = draggedNode->parentNode->children[j + 1];
//                                         draggedNode->parentNode->children[j]->id = j;
//                                     }
//                                     break;
//                                 }
//                             }
//                         }
//                         // Add to new parent
//                         node->AddChild(draggedNode);
//                     }
//                 }
//                 ImGui::EndDragDropTarget();
//             }
//             if (open) {
//                 for (int i = 0; i < node->childrenCount; ++i) {
//                     drawNodeRef(node->children[i], drawNodeRef);
//                 }
//                 ImGui::TreePop();
//             }
//         };
//         drawNode(SceneNode::getRootNode(), drawNode);
//     }

//     // Selected Node Properties
//     if (selectedNode && ImGui::CollapsingHeader("Selected Node Properties")) {
//         ImGui::Text("Label: %s", selectedNode->label);
//         ImGui::Text("Children: %d", selectedNode->childrenCount);
//         ImGui::Text("Has Mesh: %s", selectedNode->mesh ? "Yes" : "No");
//         if (selectedNode->mesh) {
//             ImGui::Text("Mesh Vertices: %d", selectedNode->mesh->positionsCount);
//             ImGui::Text("Mesh Indices: %d", selectedNode->mesh->indicesCount);
//         }
//         // Transform controls
//         glm::vec3 scale = selectedNode->modalScale;
//         if (ImGui::DragFloat3("Scale", glm::value_ptr(scale), 0.1f, 0.1f, 10.0f)) {
//             selectedNode->Scale(scale / selectedNode->modalScale); // Relative scaling
//         }
//         glm::vec3 translation(0.0f);
//         if (ImGui::DragFloat3("Translate", glm::value_ptr(translation), 0.1f)) {
//             selectedNode->Translate(translation);
//         }
//         glm::vec3 rotation(0.0f);
//         if (ImGui::DragFloat3("Rotate (Yaw/Pitch/Roll)", glm::value_ptr(rotation), 1.0f, -180.0f, 180.0f)) {
//             selectedNode->Rotate(rotation.x, glm::vec3(0, 1, 0)); // Yaw
//             selectedNode->Rotate(rotation.y, glm::vec3(1, 0, 0)); // Pitch
//             selectedNode->Rotate(rotation.z, glm::vec3(0, 0, 1)); // Roll
//         }
//         // Color
//         glm::vec3 color = selectedNode->color;
//         if (ImGui::ColorEdit3("Color", glm::value_ptr(color))) {
//             selectedNode->SetColor(color);
//         }
//         // Selection toggle
//         ImGui::Checkbox("Selected", &selectedNode->selected);
//     }
// }

// void WindowSDL::MeshOptions() {
//     // Mesh Selection
//     static int selectedMeshIdx = 0;
//     std::vector<std::string> meshNames;
//     std::vector<Mesh*> validMeshes;
//     for (int i = 0; i < 20; ++i) { // Assuming Mesh::meshes size is 20
//         if (Mesh::meshes[i]) {
//             meshNames.push_back("Mesh " + std::to_string(i) + (Mesh::meshes[i]->positionsCount > 0 ? " (" + std::to_string(Mesh::meshes[i]->positionsCount) + " verts)" : ""));
//             validMeshes.push_back(Mesh::meshes[i]);
//         }
//     }
//     if (meshNames.empty()) {
//         ImGui::Text("No meshes available.");
//         return;
//     }
//     if (selectedMeshIdx >= validMeshes.size()) selectedMeshIdx = 0;
//     const char* comboPreview = meshNames[selectedMeshIdx].c_str();
//     if (ImGui::BeginCombo("Select Mesh", comboPreview)) {
//         for (int i = 0; i < meshNames.size(); ++i) {
//             bool isSelected = (selectedMeshIdx == i);
//             if (ImGui::Selectable(meshNames[i].c_str(), isSelected)) {
//                 selectedMeshIdx = i;
//             }
//             if (isSelected) ImGui::SetItemDefaultFocus();
//         }
//         ImGui::EndCombo();
//     }

//     // Mesh Info
//     ImGui::BeginChild("Mesh Info", ImVec2(0, 100), true);
//     Mesh* selectedMesh = validMeshes[selectedMeshIdx];
//     ImGui::Text("Vertices: %d", selectedMesh->positionsCount);
//     ImGui::Text("Indices: %d", selectedMesh->indicesCount);
//     ImGui::Text("Draw Mode: %s", selectedMesh->_indexEnum == GL_UNSIGNED_INT || selectedMesh->_indexEnum == GL_UNSIGNED_SHORT ? "Indexed" : "Array");
//     ImGui::Text("VBO: %u, EBO: %u, VAO: %u", selectedMesh->VBO, selectedMesh->EBO, selectedMesh->VAO);
//     ImGui::EndChild();

//     // Mesh Actions
//     ImGui::BeginGroup();
//     if (ImGui::Button("Assign to Selected Node", ImVec2(120, 25)) && selectedNode) {
//         selectedNode->mesh = selectedMesh;
//     }
//     if (ImGui::IsItemHovered()) {
//         ImGui::SetTooltip("Assigns this mesh to the selected scene node.");
//     }
//     if (ImGui::Button("Delete Mesh", ImVec2(120, 25))) {
//         // Prototype: Mark mesh for deletion
//         delete Mesh::meshes[selectedMeshIdx];
//         Mesh::meshes[selectedMeshIdx] = nullptr;
//         selectedMeshIdx = 0;
//     }
//     if (ImGui::IsItemHovered()) {
//         ImGui::SetTooltip("Deletes the mesh and removes it from the list.");
//     }
//     if (ImGui::Button("Duplicate Mesh", ImVec2(120, 25))) {
//         // Prototype: Create a new mesh with the same data
//         for (int i = 0; i < 20; ++i) {
//             if (!Mesh::meshes[i]) {
//                 // Note: Requires access to original mesh data (positions, normals, indices)
//                 // For now, just set a placeholder
//                 Mesh::meshes[i] = new Mesh(*selectedMesh); // Assumes Mesh has a copy constructor
//                 break;
//             }
//         }
//     }
//     if (ImGui::IsItemHovered()) {
//         ImGui::SetTooltip("Creates a copy of the selected mesh.");
//     }
//     ImGui::EndGroup();

//     // Prototype: Mesh Transform (Applied to Nodes Using This Mesh)
//     if (ImGui::CollapsingHeader("Mesh Transform")) {
//         static glm::vec3 scale(1.0f);
//         static glm::vec3 translation(0.0f);
//         static glm::vec3 rotation(0.0f);
//         ImGui::DragFloat3("Scale", glm::value_ptr(scale), 0.1f, 0.1f, 10.0f);
//         ImGui::DragFloat3("Translate", glm::value_ptr(translation), 0.1f);
//         ImGui::DragFloat3("Rotate (Yaw/Pitch/Roll)", glm::value_ptr(rotation), 1.0f, -180.0f, 180.0f);
//         if (ImGui::Button("Apply to Nodes")) {
//             // Apply transform to all nodes using this mesh
//             auto applyTransform = [selectedMesh, scale, translation, rotation](SceneNode* node, auto& applyTransformRef) -> void {
//                 if (node->mesh == selectedMesh) {
//                     node->Scale(scale / node->modalScale);
//                     node->Translate(translation);
//                     node->Rotate(rotation.x, glm::vec3(0, 1, 0));
//                     node->Rotate(rotation.y, glm::vec3(1, 0, 0));
//                     node->Rotate(rotation.z, glm::vec3(0, 0, 1));
//                 }
//                 for (int i = 0; i < node->childrenCount; ++i) {
//                     applyTransformRef(node->children[i], applyTransformRef);
//                 }
//             };
//             applyTransform(SceneNode::getRootNode(), applyTransform);
//             scale = glm::vec3(1.0f);
//             translation = glm::vec3(0.0f);
//             rotation = glm::vec3(0.0f);
//         }
//     }

//     // Prototype: Mesh Import (Placeholder)
//     if (ImGui::CollapsingHeader("Mesh Import (Prototype)")) {
//         static char meshFile[128] = "";
//         ImGui::InputText("Mesh File Path", meshFile, IM_ARRAYSIZE(meshFile));
//         if (ImGui::Button("Import Mesh")) {
//             ImGui::OpenPopup("Import Status");
//             // Placeholder: Actual import requires file I/O and mesh parsing
//         }
//         if (ImGui::BeginPopup("Import Status")) {
//             ImGui::Text("Mesh import not implemented (prototype).");
//             ImGui::EndPopup();
//         }
//     }
// }
int main(){
    return 0; // Placeholder main function
}