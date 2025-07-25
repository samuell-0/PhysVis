
// void WindowSDL::INodeOptions(){  // Just select it by the picker!
    // ImGui::BeginChild("object", ImVec2((width * RATIO), 120));
    // collectNodes(selectedNode);
    
    // ImGui::BeginChild("object info", ImVec2((width * RATIO) - 100, 85));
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


    // static int selected_id = -1;

    // ImGuiTreeNodeFlags base_flags =
    //     ImGuiTreeNodeFlags_OpenOnArrow |
    //     ImGuiTreeNodeFlags_OpenOnDoubleClick |
    //     ImGuiTreeNodeFlags_SpanAvailWidth;

    // // Root nodes
    // for (int root = 0; root < 2; ++root)
    // {
    //     int root_id = 100 + root;
    //     ImGuiTreeNodeFlags root_flags = base_flags;
    //     if (selected_id == root_id)
    //         root_flags |= ImGuiTreeNodeFlags_Selected;

    //     bool root_open = ImGui::TreeNodeEx((void*)(intptr_t)root_id, root_flags, "Root %d", root);
    //     if (ImGui::IsItemClicked())
    //         selected_id = root_id;

    //     if (root_open)
    //     {
    //         // Child nodes
    //         for (int child = 0; child < 3; ++child)
    //         {
    //             int child_id = root_id * 10 + child;
    //             ImGuiTreeNodeFlags child_flags = base_flags;
    //             if (selected_id == child_id)
    //                 child_flags |= ImGuiTreeNodeFlags_Selected;

    //             bool child_open = ImGui::TreeNodeEx((void*)(intptr_t)child_id, child_flags, "Child %d.%d", root, child);
    //             if (ImGui::IsItemClicked())
    //                 selected_id = child_id;

    //             if (child_open)
    //             {
    //                 // Leaf nodes
    //                 for (int leaf = 0; leaf < 2; ++leaf)
    //                 {
    //                     int leaf_id = child_id * 10 + leaf;
    //                     ImGuiTreeNodeFlags leaf_flags = base_flags | ImGuiTreeNodeFlags_Leaf | ImGuiTreeNodeFlags_NoTreePushOnOpen;
    //                     if (selected_id == leaf_id)
    //                         leaf_flags |= ImGuiTreeNodeFlags_Selected;

    //                     ImGui::TreeNodeEx((void*)(intptr_t)leaf_id, leaf_flags, "Leaf %d.%d.%d", root, child, leaf);
    //                     if (ImGui::IsItemClicked())
    //                         selected_id = leaf_id;
    //                     // No TreePop needed for Leaf node (NoTreePushOnOpen)
    //                 }

    //                 ImGui::TreePop(); // child
    //             }
    //         }

    //         ImGui::TreePop(); // root
    //     }
    // }


// }

int main(){
    return 1;
}