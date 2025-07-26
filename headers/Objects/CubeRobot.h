#include "SceneNode/SceneNode.h"
#include "Mesh/Mesh.h"
class CubeRobot: public SceneNode {
    protected:
        SceneNode* head;
        
        SceneNode* leftArm;
        SceneNode* rightArm;
        SceneNode* leftLimb;
        SceneNode* rightLimb;
    public:
        SceneNode* body;
        CubeRobot(Mesh* mesh_, glm::vec3 color_ = glm::vec3(0.2, 0.2, 0.2), const char* label_ = "name me");
};