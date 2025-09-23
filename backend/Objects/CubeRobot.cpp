#include "CubeRobot.h"

CubeRobot::CubeRobot(const char* label_, Mesh* mesh_) : SceneNode(label_, mesh_) {
    strncpy(label, label_, sizeof(label)-1);
    label[sizeof(label)-1] = '\0';
    // Uniform scale factor
    float s = 0.5f;

    // Body (Red)
    body = new(SceneNode::nodeFreelist.GetMem()) SceneNode("body", mesh_);
    body->Scale(glm::vec3(0.7, 1.5, 0.7));
    body->Translate(glm::vec3(0, 0.3, 0)); // scaled
    AddChild(body);

    // Head (Green)
    head = new(SceneNode::nodeFreelist.GetMem()) SceneNode("head", mesh_);
    head->Scale(glm::vec3(0.4, 0.7, 0.5));
    head->Translate(glm::vec3(0, 0.7, 0));
    body->AddChild(head);

    // // Left Arm (Blue)
    leftArm = new(SceneNode::nodeFreelist.GetMem()) SceneNode("left arm", mesh_); //FIXME: rotation from the origin of a node requier traslations as a function of the angle
    leftArm->Scale(glm::vec3(0.2, 1.5, 0.2));               //Either that or we have to modify the SceneNode class so we can put the node at any position in/out side of the mesh
    leftArm->Translate(glm::vec3(0, -0.7, 0));
    leftArm->Rotate(-90.0f, glm::vec3(1, 0, 0));
    leftArm->Translate(glm::vec3(-0.5, -0.7, 1.3));              // Writing this I relized the second alternative is flexbale and might be nedded for future fetures
    
    body->AddChild(leftArm);

    // // Right Arm (Blue)
    rightArm = new(SceneNode::nodeFreelist.GetMem()) SceneNode("right arm", mesh_);
    rightArm->Scale(glm::vec3(0.2, 1.5, 0.2));        
    rightArm->Translate(glm::vec3(0, -0.7, 0));
    rightArm->Rotate(-90.0f, glm::vec3(1, 0, 0));
    rightArm->Translate(glm::vec3(0.5, -0.7, 1.3));  
    body->AddChild(rightArm);

    // Left Limb (Blue)
    leftLimb = new(SceneNode::nodeFreelist.GetMem()) SceneNode("left limb", mesh_);
    leftLimb->Scale(glm::vec3(0.2, 1.5, 0.2));
    // leftLimb->Rotate(180.0f, glm::vec3(1, 0, 0));
    leftLimb->Translate(glm::vec3(-0.2, -1.5, 0));
    body->AddChild(leftLimb);

    // Right Limb (Blue)
    rightLimb = new(SceneNode::nodeFreelist.GetMem()) SceneNode("right limb", mesh_);
    rightLimb->Scale(glm::vec3(0.2, 1.5, 0.2));
    // rightLimb->Rotate(180.0f, glm::vec3(1, 0, 0));
    rightLimb->Translate(glm::vec3(0.2, -1.5, 0));
    body->AddChild(rightLimb);
}
CubeRobot::~CubeRobot(){
    // NOTE: I think SceneNode handels the deletion of children
    
    // delete head;
    // delete leftArm;
    // delete rightArm;
    // delete leftLimb;
    // delete rightLimb;
}