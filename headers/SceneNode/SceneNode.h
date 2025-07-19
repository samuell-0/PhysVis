#include "Mesh/Mesh.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "Camera/Camera.h"
#include "Shader/Shader.h"

class SceneNode{
    protected:
        glm::mat4 model; //a private matrix used to trasform in local space
        glm::mat4 worldTransform; // the matrix the same as the parent node
        glm::vec3 color;
        glm::vec3 modalScale;
        Mesh* mesh;
        SceneNode* parentNode;
        SceneNode* children[10];
        int childrenCount;
        int id;
    public:
        SceneNode(Mesh* mesh_ = NULL, glm::vec3 color_ = glm::vec4(1, 1, 1, 1));
        ~SceneNode();
        void Update();
        void Draw(int shader_index = 0);
        void AddChild(SceneNode* child);
        void SetParent(SceneNode* parent);
        void Scale(glm::vec3 scale);
        void Translate(glm::vec3 translation);
        void Rotate(float angle, glm::vec3 axis);
        glm::mat4 GetWorldTransform(){return worldTransform;}
        void        SetColor(glm::vec3 new_color);
        glm::mat4   GetTransform() const {return model;}
        Mesh*       GetMesh() const {return mesh;}
        SceneNode*  GetParentNode() const {return parentNode;}
        SceneNode** GetChildren() {return children;}
        int*        GetChildrenCount() {return &childrenCount;}
};
