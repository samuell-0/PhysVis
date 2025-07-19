#include "SceneNode/SceneNode.h"
#include "Mesh/Mesh.h"
class CubeRobot: public SceneNode {
    protected:
        SceneNode* head;
        SceneNode* body;
        SceneNode* leftArm;
        SceneNode* rightArm;
        SceneNode* leftLimb;
        SceneNode* rightLimb;
    public:
        CubeRobot(Mesh* mesh_, glm::vec3 color_);
        void nDraw();
};