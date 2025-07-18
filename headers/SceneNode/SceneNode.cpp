#include "SceneNode.h"
#include <iostream>
SceneNode::SceneNode(Mesh* mesh_, glm::vec3 color_){
    mesh            = mesh_;
    color           = color_;
    parentNode      = NULL;
    modalScale      = glm::vec3(1, 1, 1);
    worldTransform  = glm::mat4(1);
    transform       = glm::mat4(1);
}
SceneNode::~SceneNode(){// why do we use void here tho?!
    for (int i = 0; i < childrenCount; ++i) delete children[i];
}
void SceneNode::Draw(int shader_index){
    if (Shader::inUse != shader_index) Shader::Use(shader_index);
    Shader::shaders[shader_index ]-> setmat4("Model", transform);
    Shader::shaders[shader_index ]-> setmat3("NormalMatrix", glm::transpose(glm::inverse(glm::mat3(transform))));
    Shader::shaders[shader_index ]-> setfloatv3("ObjColor", color);
    mesh->ArrDraw();
}
void SceneNode::UpdateScene(){
    if (parentNode) worldTransform = parentNode->worldTransform * transform;
    else worldTransform = transform; //what we do in the local space is all that is.
    for (int i = 0; i < childrenCount; ++i){
        children[i]->UpdateScene();
        Draw();
    }
}
void SceneNode::AddChild(SceneNode* child){
    children[childrenCount] = child;
    childrenCount++;
}

void SceneNode::Scale(glm::vec3 scale){
    transform = glm::scale(transform, scale);
}
void SceneNode::Translate(glm::vec3 translate){
    transform = glm::translate(transform, translate);
}
void SceneNode::SetColor(glm::vec3 new_color){ color = new_color;}
void SceneNode::Rotate(float angle, glm::vec3 axis){
    transform = glm::rotate(transform, glm::radians(angle), glm::normalize(axis));
}