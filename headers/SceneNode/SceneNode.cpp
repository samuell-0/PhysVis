#include "SceneNode.h"
#include <iostream>
#include <functional>

// Define static members
GLuint SceneNode::pickingFBO = 0;
GLuint SceneNode::pickingTexture = 0;
GLuint SceneNode::depthRBO = 0;
Shader* SceneNode::pickerShader = nullptr;
SceneNode* SceneNode::root = nullptr;
SceneNode* SceneNode::selectedNode = nullptr;

SceneNode::SceneNode(const char* label_, Mesh* mesh_, glm::vec3 color_, SceneNode* parent): mesh(mesh_), parentNode(parent), color(color_), label(label_), childrenCount(0), modalScale(glm::vec3(1, 1, 1)), worldTransform(glm::mat4(1)), modalPos(glm::vec3(0.0f)), selected(true) {
    for (int i = 0; i < MAX_CHILDREN_COUNT; ++i){
        children[i] = nullptr;
    }
    modalOrientation = glm::quat(1, 0, 0, 0);
    if(parentNode) parentNode->AddChild(this);

    // else std::cerr << "Error: Root Node not set" << label_ << std::endl; // We can also instead do 'CreateRootNode' to set the root node
}
SceneNode::~SceneNode() {
    // Clean up children
    for (int i = 0; i < childrenCount; ++i) {
        if (children[i]) {
            delete children[i];
            children[i] = nullptr;
        }
    }
}

void SceneNode::Close(){

    glDeleteFramebuffers(1, &pickingFBO);
    glDeleteTextures(1, &pickingTexture);
    glDeleteRenderbuffers(1, &depthRBO);

    delete root;// delete the scene all together
    // if (mesh) {// note: we might reuse the mesh, so we don't delete it here
    //     delete mesh;
    //     mesh = nullptr;
    // }
}
glm::mat4   SceneNode::GetTransform() const {
    return glm::translate(glm::mat4_cast(modalOrientation), modalPos);
}
SceneNode* SceneNode::CreateRootNode(int width, int height) {// NOTE: any typical shader becomes relevent only if we have Scences, 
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
        return nullptr;
    }

    // Unbind the framebuffer to avoid accidental rendering to it
    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    // pickin setup done
    pickerShader = new Shader("Picker Shader", "/home/saros/Cpp/GLSL/Picking/Pickingvert.glsl", "/home/saros/Cpp/GLSL/Picking/Pickingfrag.glsl");

    Shader* defaultShader = new Shader("Default Shader", "/home/saros/Cpp/GLSL/Lighting/Lvert.glsl", "/home/saros/Cpp/GLSL/Lighting/Lfrag.glsl");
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

    root = new SceneNode("root", nullptr, glm::vec3(1, 1, 1), nullptr);
    selectedNode = root;
    return selectedNode;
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
    if (shader_index >= 0 && Shader::inUse != shader_index) Shader::Use(shader_index);
    Shader::shaders[Shader::inUse]->setmat4("transform", Camera::transform);
    Shader::shaders[Shader::inUse]-> setmat4("model", glm::scale(worldTransform, modalScale));
    Shader::shaders[Shader::inUse]-> setmat3("normalMatrix", glm::transpose(glm::inverse(glm::mat3(worldTransform))));
    Shader::shaders[Shader::inUse]-> setfloatv3("ObjColor", color);
    if (mesh) mesh                -> Draw(); // FIXME:Changing between ArrDraw and ElemDraw should be automated by the mesh class. UPDATE: I think this is done now.
}
void SceneNode::Update(int index){
    if (parentNode) worldTransform = parentNode->GetTransform() * GetTransform();
    else worldTransform = GetTransform();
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
    modalPos += translation;
}
void SceneNode::SetColor(glm::vec3 new_color){ color = new_color;}
void SceneNode::Rotate(float angle, glm::vec3 axis){
    // modalOrientation = glm::angleAxis(angle, axis) * modalOrientation;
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