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
        CubeRobot(const char* label_, Mesh* mesh_);
        ~CubeRobot();
};