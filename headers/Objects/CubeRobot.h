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
        CubeRobot(Mesh* m, glm::vec4 color);
        void Draw(){UpdateScene();}
};