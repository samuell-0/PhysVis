#include "Mesh/Mesh.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "Camera/Camera.h"
#include "Shader/Shader.h"

class SceneNode{
    protected:
        glm::mat4 transform; //a private matrix used to trasform in local space
        glm::mat4 worldTransform; // the matrix the same as the parent node
        glm::vec3 color;
        glm::vec3 modalScale;
        Mesh* mesh;
        SceneNode* parentNode;
        SceneNode** children;
        int childrenCount;
        int id;
    public:
        SceneNode(Mesh* mesh_ = NULL, glm::vec3 color_ = glm::vec4(1, 1, 1, 1));
        ~SceneNode();// why do we use void here tho?!
        void UpdateScene();
        void Draw(int shader_index = 0);
        void AddChild(SceneNode* child);
        void Scale(glm::vec3 scale);
        void Translate(glm::vec3 translate);
        void Rotate(float angle, glm::vec3 axis);
        void        SetColor(glm::vec3 new_color);
        glm::mat4   GetTransform() const {return transform;}
        Mesh*       GetMesh() const {return mesh;}
        SceneNode*  GetParentNode() const {return parentNode;}
        SceneNode** GetChildren() {return children;}
        int*        GetChildrenCount() {return &childrenCount;}
};
