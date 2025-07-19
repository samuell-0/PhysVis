#include "SceneNode.h"
#include <iostream>
SceneNode::SceneNode(Mesh* mesh_, glm::vec3 color_){
    mesh            = mesh_;
    color           = color_;
    parentNode      = NULL;
    modalScale      = glm::vec3(1, 1, 1);
    worldTransform  = glm::mat4(1);
    model       = glm::mat4(1);
    childrenCount   = 0;
    for (int i = 0; i < 10; ++i){
        children[i] = nullptr;
    }
}
SceneNode::~SceneNode(){// why do we use void here tho?!
    for (int i = 0; i < childrenCount; ++i) delete children[i];
}
void SceneNode::Draw(int shader_index){
    if (Shader::inUse != shader_index) Shader::Use(shader_index);
    Shader::shaders[shader_index ]-> setmat4("Model", glm::scale(worldTransform, modalScale));
    Shader::shaders[shader_index ]-> setmat3("NormalMatrix", glm::mat4(1));
    Shader::shaders[shader_index ]-> setfloatv3("ObjColor", color);
    if (mesh) mesh->ArrDraw();
    std::cout << "drawn" << std::endl;
}
void SceneNode::Update(){
    if (parentNode) worldTransform = parentNode->GetWorldTransform() * model;
    else worldTransform = model;
    for (int i = 0; i < childrenCount; ++i){
        std::cout << i << std::endl;
        children[i]->Update();

    }
    Draw();
}
void SceneNode::AddChild(SceneNode* child){
    children[childrenCount] = child;
    child->SetParent(this);
    childrenCount++;
}
void SceneNode::SetParent(SceneNode* parent){ parentNode = parent; }
void SceneNode::Scale(glm::vec3 scale){
    modalScale = scale;
}
void SceneNode::Translate(glm::vec3 translation){
    model = glm::translate(model, translation);
}
void SceneNode::SetColor(glm::vec3 new_color){ color = new_color;}
void SceneNode::Rotate(float angle, glm::vec3 axis){
    model = glm::rotate(model, glm::radians(angle), glm::normalize(axis));
}