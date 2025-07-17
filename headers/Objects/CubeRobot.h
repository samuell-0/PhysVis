#include "SceneNode/SceneNode.h"

class CubeRobot: public SceneNode {
    protected:
        SceneNode* head;
        SceneNode* leftArm;
        SceneNode* rightArm;
        SceneNode* leftLimb;
        SceneNode* rightLimb;
    public:
        CubeRobot(void);
        void Update();
        void Draw();
};