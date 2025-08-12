#include "SceneNode.h"
#include <iostream>
#include <functional>
SceneNode::SceneNode(const char* label_, Mesh* mesh_, SceneNode* parent_, glm::vec3 color_): mesh(mesh_), color(color_), parentNode(parent_), label(label_), childrenCount(0), modalScale(glm::vec3(1, 1, 1)), worldTransform(glm::mat4(1)), model(glm::mat4(1)), selected(true) {
    for (int i = 0; i < MAX_CHILDREN_COUNT; ++i){
        children[i] = nullptr;
    }
    if(parentNode) parentNode->AddChild(this);
}
SceneNode::~SceneNode() {
    // Clean up children
    for (int i = 0; i < childrenCount; ++i) {
        if (children[i]) {
            delete children[i];
            children[i] = nullptr;
        }
    }
    // note: might be used in the future
    // if (mesh) {
    //     delete mesh;
    //     mesh = nullptr;
    // }
}
SceneNode* SceneNode::getRootNode() {
    static SceneNode rootNode("Root Node", NULL, nullptr);
    return &rootNode;
}
void SceneNode::pDraw(glm::vec3 c) const{
    for (int i = 0; i < childrenCount; ++i){
        if (children[i]->mesh) {
        Shader::shaders[0]-> setmat4("Model", glm::scale(children[i]->worldTransform, children[i]->modalScale));
        Shader::shaders[0]-> setfloatv3("ObjColor", c);
        children[i] -> mesh -> Draw();
        }
        children[i]->pDraw(c);
    }
}
void SceneNode::pDraw() const{
    for (int i = 0; i < childrenCount; ++i){
        if (children[i]->mesh) {
        Shader::shaders[0]-> setmat4("Model", glm::scale(children[i]->worldTransform, children[i]->modalScale));
        Shader::shaders[0]-> setfloatv3("ObjColor", children[i]->GetEncodedColor());
        children[i] -> mesh -> Draw();
        }
        children[i]->pDraw(children[i]->GetEncodedColor());
    }
    if (mesh){
        Shader::shaders[0]-> setmat4("Model", glm::scale(worldTransform, modalScale));
        Shader::shaders[0]-> setfloatv3("ObjColor",  glm::vec3(1, 1, 1));
        mesh -> Draw();
    }
}
void SceneNode::_Draw(int shader_index){
    if (Shader::inUse != shader_index) Shader::Use(shader_index);
    Shader::shaders[shader_index ]-> setmat4("Model", glm::scale(worldTransform, modalScale));
    Shader::shaders[shader_index ]-> setmat3("NormalMatrix", glm::transpose(glm::inverse(glm::mat3(worldTransform))));
    Shader::shaders[shader_index ]-> setfloatv3("ObjColor", color);
    if (mesh) mesh                -> Draw(); // FIXME:Changing between ArrDraw and ElemDraw should be automated by the mesh class. UPDATE: I think this is done now.
}
void SceneNode::Update(int index){
    if (parentNode) worldTransform = parentNode->GetWorldTransform() * model;
    else worldTransform = model;
    for (int i = 0; i < childrenCount; ++i){
        children[i]->Update(index);
    }
    if(selected) _Draw(index);
}
void SceneNode::AddChild(SceneNode* child){
    children[childrenCount] = child;
    child->SetParent(this);
    child->id = childrenCount;
    childrenCount++;
}
void SceneNode::SetParent(SceneNode* parent){ parentNode = parent; }
void SceneNode::Scale(glm::vec3 scale){
    modalScale *= scale;
}
void SceneNode::Scale(float uniform_scale){
    modalScale *= uniform_scale;
}
void SceneNode::RecursiveScale(glm::vec3 scale){
    Scale(scale);
    for (int i = 0; i < childrenCount; ++i) children[i]->RecursiveScale(scale);
}
void SceneNode::RecursiveScale(float uniform_scale){
    Scale(uniform_scale);
    for (int i = 0; i < childrenCount; ++i) children[i]->RecursiveScale(uniform_scale);
}
void SceneNode::Translate(glm::vec3 translation){
    model = glm::translate(model, translation);
}
void SceneNode::SetColor(glm::vec3 new_color){ color = new_color;}
void SceneNode::Rotate(float angle, glm::vec3 axis){
    model = glm::rotate(model, glm::radians(angle), glm::normalize(axis));
}
glm::vec3 SceneNode::GetEncodedColor() const{
    float r, g, b;
    if (!parentNode) throw("hey there. no parent node here.");
    else{
        r = ((id >> 16) & 0xFF) / 255.0f;
        g = ((id >> 8) & 0xFF) / 255.0f;
        b = (id & 0xFF) / 255.0f;
    }
    return glm::vec3(r, g, b);
}
int SceneNode::DecodeColor(int r, int g, int b){
    int R = static_cast<int>(r);
    int G = static_cast<int>(g);
    int B = static_cast<int>(b);
    return (R << 16) | (G << 8) | B;
}
void SceneNode::_ChangeSelectedState(bool _selected){
    selected = _selected;
    static int i = 0;
    // std::cout << "label: " << label << " state: " << selected << i++ << std::endl;
    for(int i = 0; i < childrenCount; ++i) children[i]->_ChangeSelectedState(_selected);
}