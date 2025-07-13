
#include <imgui_manager.h>






void IInit(){
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplSDL3_NewFrame();
    ImGui::NewFrame();
    ImGui::Begin("Control Panel");
}

void IRender(){
    ImGui::End();
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

void ITest(){
    ImGui::Text("Hello, world!");
    ImGui::TextColored(ImVec4(1,0,0,1), "Red Text!");
    ImGui::TextWrapped("This text will wrap inside the window width.");
    static char buf[128] = "";
    ImGui::InputText("Input Text", buf, sizeof(buf));
    static int item_current = 0;
    const char* items[] = { "Apple", "Banana", "Cherry" };
    ImGui::Combo("Fruits", &item_current, items, IM_ARRAYSIZE(items));
    ImGui::Text("Hover me");
    if (ImGui::IsItemHovered())
        ImGui::SetTooltip("This is a helpful tooltip.");

}
