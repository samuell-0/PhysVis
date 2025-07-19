#include "CubeRobot.h"

CubeRobot::CubeRobot(Mesh* mesh_, glm::vec3 color_) : SceneNode() {
    // Uniform scale factor
    float s = 0.01f;

    // Body (Red)
    body = new SceneNode(mesh_, glm::vec4(1, 0, 0, 1));
    body->Scale(glm::vec3(0.7, 1.5, 0.7));
    body->Translate(glm::vec3(0, 0.3, 0)); // scaled
    AddChild(body);

    // Head (Green)
    head = new SceneNode(mesh_, glm::vec4(0, 1, 0, 1));
    head->Scale(glm::vec3(0.4, 0.7, 0.5));
    head->Translate(glm::vec3(0, 0.7, 0));
    body->AddChild(head);

    // // Left Arm (Blue)
    leftArm = new SceneNode(mesh_, glm::vec4(0, 0, 1, 1)); //FIXME: rotation from the origin of a node requier traslations as a function of the angle
    leftArm->Scale(glm::vec3(0.2, 1.5, 0.2));               //Either that or we have to modify SceneNode so we can put the node at any position in/out side of the mesh
    leftArm->Translate(glm::vec3(-0.6, 0, 0));              // Writing this I relized the second alternative is flexbale and might be nedded for future fetures
    leftArm->Rotate(90.0f, glm::vec3(1, 0, 0));
    body->AddChild(leftArm);

    // // Right Arm (Blue)
    // rightArm = new SceneNode(mesh_, glm::vec4(0, 0, 1, 1));
    // rightArm->Scale(glm::vec3(3, 18, 3) * s);
    // rightArm->Rotate(180.0f, glm::vec3(1, 0, 0));
    // rightArm->Translate(glm::vec3(12, 30, -1) * s);
    // body->AddChild(rightArm);

    // // Left Limb (Blue)
    // leftLimb = new SceneNode(mesh_, glm::vec4(0, 0, 1, 1));
    // leftLimb->Scale(glm::vec3(3, 17.5, 3) * s);
    // leftLimb->Rotate(180.0f, glm::vec3(1, 0, 0));
    // leftLimb->Translate(glm::vec3(-8, 0, 0) * s);
    // body->AddChild(leftLimb);

    // // Right Limb (Blue)
    // rightLimb = new SceneNode(mesh_, glm::vec4(0, 0, 1, 1));
    // rightLimb->Scale(glm::vec3(3, 17.5, 3) * s);
    // rightLimb->Rotate(180.0f, glm::vec3(1, 0, 0));
    // rightLimb->Translate(glm::vec3(8, 0, 0) * s);
    // body->AddChild(rightLimb);
}


void CubeRobot::nDraw(){
    for (int i = 0; i < childrenCount; ++i){
        children[i]->Draw();
    }
}