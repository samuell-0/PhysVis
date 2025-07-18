#include "CubeRobot.h"

// void CubeRobot::Draw(){}
CubeRobot::CubeRobot(Mesh* cube, glm::vec4 color): SceneNode(cube, color)
{
    // Red !
    body = new SceneNode ( cube , glm::vec4 (1 ,0 ,0 ,1));
    body->Scale(glm::vec3(10 ,15 ,5));
    body->Translate(glm::vec3(0 ,35 ,0));
    AddChild(body);

    head = new SceneNode ( cube , glm::vec4 (0 ,1 ,0 ,1)); // Green !
    head->Scale(glm::vec3(5 ,5 ,5));
    head->Translate(glm::vec3(0 ,30 ,0));
    body->AddChild ( head );

    leftArm = new SceneNode ( cube , glm::vec4 (0 ,0 ,1 ,1)); // Blue !
    leftArm->Scale(glm::vec3(3 , -18 ,3));
    leftArm->Translate(glm::vec3( -12 ,30 , -1));
    body->AddChild ( leftArm );

    rightArm = new SceneNode ( cube , glm::vec4 (0 ,0 ,1 ,1)); // Blue !
    rightArm->Scale(glm::vec3(3 , -18 ,3));
    rightArm->Translate(glm::vec3(12 ,30 , -1));
    body->AddChild ( rightArm );

    SceneNode * leftLeg = new SceneNode ( cube , glm::vec4 (0 ,0 ,1 ,1)); // Blue !
    leftLeg->Scale(glm::vec3(3 , -17.5 ,3));
    leftLeg->Translate(glm::vec3( -8 ,0 ,0));
    body->AddChild ( leftLeg );
    SceneNode * rightLeg = new SceneNode ( cube , glm::vec4 (0 ,0 ,1 ,1)); // Blue !
    rightLeg->Scale(glm::vec3(3 , -17.5 ,3));

    rightLeg->Translate(glm::vec3( 8 ,0 ,0));
    body->AddChild ( rightLeg );
}