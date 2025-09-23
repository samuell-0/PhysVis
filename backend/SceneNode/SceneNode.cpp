#include "SceneNode.h"
#include <iostream>
#include <functional>

// Define static members
GLuint SceneNode::pickingFBO = 0;
GLuint SceneNode::pickingTexture = 0;
GLuint SceneNode::depthRBO = 0;
SceneNode* SceneNode::root = nullptr;
SceneNode* SceneNode::selectedNode = nullptr;
FreeList SceneNode::nodeFreelist(sizeof(SceneNode), MAX_NODES_COUNT);
// RenderItem renderArr[MAX_RENDABLES_COUNT] = { glm::mat4(1), nullptr, glm::vec3(1,1,1), 0 };// Make me a map
// RenderItem updateArr[MAX_RENDABLES_COUNT] = { glm::mat4(1), nullptr, glm::vec3(1,1,1), 0 };
std::unordered_map<unsigned int, RenderItem> Array1;
std::unordered_map<unsigned int, RenderItem> Array2;
std::unordered_map<unsigned int, RenderItem>* SceneNode::frontBuffer = &Array1;
std::unordered_map<unsigned int, RenderItem>* SceneNode::backBuffer  = &Array2;
// RenderItem (*SceneNode::frontBuffer)[MAX_RENDABLES_COUNT] = &renderArr;
// RenderItem (*SceneNode::backBuffer)[MAX_RENDABLES_COUNT] = &updateArr;


SceneNode::SceneNode(const char* label_, Mesh* mesh_, SceneNode* parent_, glm::vec3 color_)
    : mesh(mesh_), parentNode(parent_), color(color_), childrenCount(0), localScale(glm::vec3(1, 1, 1)), 
    localOrientation(glm::quat(1, 0, 0, 0)), worldTransform(glm::mat4(1)), localPos(glm::vec3(0.0f)), show(true)
    {
    for (int i = 0; i < MAX_CHILDREN_COUNT; ++i){
        children[i] = nullptr;
    }
    // strcpy(label, label_);
    strncpy(label, label_, sizeof(label)-1);// In case label_ is longer than label
    label[sizeof(label)-1] = '\0';

    if(parentNode)
        parentNode->AddChild(this);
    else{
        root = this;
        selectedNode = this;
        shaderIndex = 0;
    }
    shaderIndex = 0;
    if (mesh){
        (*backBuffer)[id].worldTransform = worldTransform;
        (*backBuffer)[id].color = color;
        (*backBuffer)[id].mesh = mesh;
        (*backBuffer)[id].shaderIndex = shaderIndex;

        (*frontBuffer)[id].worldTransform = worldTransform;
        (*frontBuffer)[id].color = color;
        (*frontBuffer)[id].mesh = mesh;
        (*frontBuffer)[id].shaderIndex = shaderIndex;;
    }
    }
void SceneNode::Delete(){
    this->~SceneNode();
    nodeFreelist.Free(this);
}
SceneNode::~SceneNode() {
    // FIXME: check again
    if (parentNode){
        parentNode->children[id] = nullptr;// can i?
        uCompactArray(parentNode->children, parentNode->childrenCount);
        parentNode->childrenCount--;
    }
    for (int i = 0; i < childrenCount; ++i)
        if (children[i])
            children[i]->Delete();
}

void SceneNode::Close(){
    // Move to shader and remove this method
    glDeleteFramebuffers(1, &pickingFBO);
    glDeleteTextures(1, &pickingTexture);
    glDeleteRenderbuffers(1, &depthRBO);

    // if (root) root->Delete();// no need to delete root because all nodes are in the freelist. see next line.
    // nodeFreelist.~FreeList();// no need to call destructor explicitly because it will be called automatically at program termination
}
glm::mat4   SceneNode::GetTransform() const {
    return glm::translate(glm::mat4(1), localPos) * glm::mat4_cast(localOrientation);
}
// SceneNode* SceneNode::CreateRootNode(int width, int height) {// NOTE: any typical shader becomes relevent only if we have Scences, 
//     // Generate and bind a framebuffer Mesh for color picking
//     glGenFramebuffers(1, &pickingFBO);
//     glBindFramebuffer(GL_FRAMEBUFFER, pickingFBO);

//     // Generate and bind a texture to store the color picking results
//     glGenTextures(1, &pickingTexture);
//     glBindTexture(GL_TEXTURE_2D, pickingTexture);

//     // Generate and bind a renderbuffer for depth testing in the picking pass
//     glGenRenderbuffers(1, &depthRBO);
//     glBindRenderbuffer(GL_RENDERBUFFER, depthRBO);

//     // Allocate storage for the picking texture (RGB8, no initial data)
//     glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB8, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, nullptr);
//     // Set texture filtering to nearest for accurate color picking
//     glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
//     glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
//     // Attach the texture to the framebuffer as the color attachment
//     glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, pickingTexture, 0);
//     GLenum buffers[] = { GL_COLOR_ATTACHMENT0 };
//     glDrawBuffers(1, buffers);

//     // Allocate storage for the depth renderbuffer
//     glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT24, width, height);
//     // Attach the renderbuffer to the framebuffer as the depth attachment
//     glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, depthRBO);

//     // Check if the framebuffer is complete and ready for rendering
//     if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
//         std::cerr << "Picking FBO not complete!\n";
//         return nullptr;
//     }

//     // Unbind the framebuffer to avoid accidental rendering to it
//     glBindFramebuffer(GL_FRAMEBUFFER, 0);

//     // pickin setup done

//     root = new(SceneNode::nodeFreelist.GetMem()) SceneNode("root", nullptr, nullptr);
//     selectedNode = root;
//     return selectedNode;
// }
void SceneNode::pDraw(glm::vec3 c) const{
    for (int i = 0; i < childrenCount; ++i){
        if (children[i]->mesh) {
        ((Shader*)Shader::shaderFreelist[0])-> setmat4("Model", glm::scale(children[i]->worldTransform, children[i]->localScale));
        ((Shader*)Shader::shaderFreelist[0])-> setfloatv3("ObjColor", c);
        children[i] -> mesh -> Draw();
        }
        children[i]->pDraw(c);
    }
}
void SceneNode::pDraw() const{
    for (int i = 0; i < childrenCount; ++i){
        if (children[i]->mesh) {
        ((Shader*)Shader::shaderFreelist[0])-> setmat4("Model", glm::scale(children[i]->worldTransform, children[i]->localScale));
        ((Shader*)Shader::shaderFreelist[0])-> setfloatv3("ObjColor", children[i]->GetEncodedColor());
        children[i] -> mesh -> Draw();
        }
        children[i]->pDraw(children[i]->GetEncodedColor());
    }
    if (mesh){
        ((Shader*)Shader::shaderFreelist[0])-> setmat4("Model", glm::scale(worldTransform, localScale));
        ((Shader*)Shader::shaderFreelist[0])-> setfloatv3("ObjColor",  glm::vec3(1, 1, 1));
        mesh -> Draw();
    }
}
void SceneNode::draw() const{
    if (!mesh || !show) return;
    ((Shader*)Shader::shaderFreelist[shaderIndex])-> setmat4("model", glm::translate(glm::scale(((*frontBuffer)[id]).worldTransform, localScale), mesh->localMeshPos));
    ((Shader*)Shader::shaderFreelist[shaderIndex])-> setmat3("normalMatrix", glm::transpose(glm::inverse(glm::mat3(worldTransform))));
    ((Shader*)Shader::shaderFreelist[shaderIndex])-> setfloatv3("ObjColor", ((*frontBuffer)[id]).color);
    mesh-> Draw(); // FIXME:Changing between ArrDraw and ElemDraw should be automated by the mesh class. UPDATE: I think this is done now.
}
void SceneNode::Render() const{
    draw();
    for (int i = 0; i < childrenCount; ++i){
        children[i]->Render();
    }
}
void SceneNode::Update(){// Updates the back/update buffer
    if (parentNode) {
        worldTransform = parentNode->GetTransform() * GetTransform();
    } else {
        worldTransform = GetTransform();
    }
    // Update the render and update buffers
    if (mesh) {
        (*backBuffer)[id].worldTransform = worldTransform;
        (*backBuffer)[id].color = color;
        (*backBuffer)[id].mesh = mesh;
        (*backBuffer)[id].shaderIndex = shaderIndex;
    }

    for (int i = 0; i < childrenCount; ++i) {
        children[i]->Update();
    }
}
void SceneNode::AddChild(SceneNode* child){
    children[childrenCount] = child;
    child->parentNode = this;
    child->id = childrenCount;
    childrenCount++;
}
void SceneNode::Scale(glm::vec3 scale){
    localScale *= scale;
}
void SceneNode::Scale(float uniform_scale){
    float curr_rel_scale = (localScale.x > localScale.y)?
                        ((localScale.x > localScale.z)  ?
                            localScale.x: localScale.z)
                        :((localScale.y > localScale.z) ?
                            localScale.y: localScale.z);
    localScale *= (uniform_scale  / curr_rel_scale);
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
    localPos += translation;
}
void SceneNode::Rotate(float angle, glm::vec3 axis){
    localOrientation = glm::angleAxis(angle, axis) * localOrientation;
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
unsigned int SceneNode::DecodeColor(int r, int g, int b){
    int R = static_cast<int>(r);
    int G = static_cast<int>(g);
    int B = static_cast<int>(b);
    return (R << 16) | (G << 8) | B;
}
void SceneNode::_ChangeSelectedState(bool _selected){
    show = _selected;// TOFIX: I am setting this twice if I am using a checkbox!
    static int i = 0;
    for(int i = 0; i < childrenCount; ++i) children[i]->_ChangeSelectedState(_selected);
}