#include "Mesh/Mesh.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "Camera/Camera.h"

class SceneNode{
    protected:
        glm::mat4 transform;
        glm::vec4 color;
        Mesh* mesh;
        SceneNode* parentNode;
        SceneNode** children;
        int childrenCount;
        int id;
    public:
        SceneNode(Mesh* mesh = NULL, glm::vec4 color = glm::vec4(1, 1, 1, 1));
        ~SceneNode(void);// why do we use void here tho?!
        void Draw();
        
        glm::mat4   GetTransform() const {return transform;}
        glm::vec4   GetColor() const {return color;}
        Mesh*       GetMesh() const {return mesh;}
        SceneNode*  GetParentNode() const {return parentNode;}
        SceneNode** GetChildren() {return children;}
        int*        GetChildrenCount() {return &childrenCount;}
};
