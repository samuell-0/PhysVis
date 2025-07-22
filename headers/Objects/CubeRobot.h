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
        CubeRobot(Mesh* mesh_, glm::vec3 color_, const char* label_);
};