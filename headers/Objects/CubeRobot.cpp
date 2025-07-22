#include "CubeRobot.h"

CubeRobot::CubeRobot(Mesh* mesh_, glm::vec3 color_, const char* label_) : SceneNode(NULL, color_, label_) {
    // Uniform scale factor
    float s = 0.5f;

    // Body (Red)
    body = new SceneNode(mesh_, glm::vec4(1, 0, 0, 1), "body");
    body->Scale(glm::vec3(0.7, 1.5, 0.7));
    body->Translate(glm::vec3(0, 0.3, 0)); // scaled
    AddChild(body);

    // Head (Green)
    head = new SceneNode(mesh_, glm::vec4(0, 1, 0, 1), "head");
    head->Scale(glm::vec3(0.4, 0.7, 0.5));
    head->Translate(glm::vec3(0, 0.7, 0));
    body->AddChild(head);

    // // Left Arm (Blue)
    leftArm = new SceneNode(mesh_, glm::vec4(0, 0, 1, 1), "left arm"); //FIXME: rotation from the origin of a node requier traslations as a function of the angle
    leftArm->Scale(glm::vec3(0.2, 1.5, 0.2));               //Either that or we have to modify the SceneNode class so we can put the node at any position in/out side of the mesh
    leftArm->Translate(glm::vec3(0, -0.7, 0));
    leftArm->Rotate(-90.0f, glm::vec3(1, 0, 0));
    leftArm->Translate(glm::vec3(-0.5, -0.7, 1.3));              // Writing this I relized the second alternative is flexbale and might be nedded for future fetures
    
    body->AddChild(leftArm);

    // // Right Arm (Blue)
    rightArm = new SceneNode(mesh_, glm::vec4(0, 0, 1, 1), "right arm");
    rightArm->Scale(glm::vec3(0.2, 1.5, 0.2));        
    rightArm->Translate(glm::vec3(0, -0.7, 0));
    rightArm->Rotate(-90.0f, glm::vec3(1, 0, 0));
    rightArm->Translate(glm::vec3(0.5, -0.7, 1.3));  
    body->AddChild(rightArm);

    // Left Limb (Blue)
    leftLimb = new SceneNode(mesh_, glm::vec4(0, 0, 1, 1), "left leg");
    leftLimb->Scale(glm::vec3(0.2, 1.5, 0.2));
    // leftLimb->Rotate(180.0f, glm::vec3(1, 0, 0));
    leftLimb->Translate(glm::vec3(-0.2, -1.5, 0));
    body->AddChild(leftLimb);

    // Right Limb (Blue)
    rightLimb = new SceneNode(mesh_, glm::vec4(0, 0, 1, 1), "right leg");
    rightLimb->Scale(glm::vec3(0.2, 1.5, 0.2));
    // rightLimb->Rotate(180.0f, glm::vec3(1, 0, 0));
    rightLimb->Translate(glm::vec3(0.2, -1.5, 0));
    body->AddChild(rightLimb);
}
