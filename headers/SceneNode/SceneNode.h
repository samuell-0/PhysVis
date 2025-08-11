#pragma once
#include "Mesh/Mesh.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "Camera/Camera.h"
#include "Shader/Shader.h"
#define MAX_CHILDREN_COUNT 10
class SceneNode{

    protected:
        glm::mat4 model; //a private matrix used to trasform in local space
        glm::mat4 worldTransform; // the matrix the same as the parent node
        glm::vec3 color;
        glm::vec3 modalScale;
    public:
        int id;
        bool selected;
        Mesh* mesh;
        SceneNode* parentNode;
        SceneNode* children[MAX_CHILDREN_COUNT];
        int childrenCount;
        const char* label;

        SceneNode(const char* label_ = "name me", Mesh* mesh_ = NULL, SceneNode* parent_ = getRootNode(), glm::vec3 color_ = glm::vec4(1, 1, 1, 1));
        ~SceneNode();
        static SceneNode* getRootNode() {
            std::cout << "\nhere";
            static SceneNode rootNode("Root Node", NULL, nullptr);
            return &rootNode;
        }
        void Update(int index = 0);
        void _Draw(int shader_index = 0);
        void pDraw(glm::vec3 c) const;
        void pDraw() const;
        void AddChild(SceneNode* child);
        void SetParent(SceneNode* parent);
        void Scale(glm::vec3 scale);
        void Scale(float uniform_scale);
        void RecursiveScale(glm::vec3 scale);
        void RecursiveScale(float uniform_scale);
        void Translate(glm::vec3 translation);
        void Rotate(float angle, glm::vec3 axis);
        glm::mat4   GetWorldTransform(){return worldTransform;}
        void        SetColor(glm::vec3 new_color);
        glm::mat4   GetTransform() const {return model;}
        int*        GetChildrenCount() {return &childrenCount;}
        glm::vec3   GetEncodedColor() const;
        static int  DecodeColor(int r, int g, int b);
        void _ChangeSelectedState(bool _selected);
};
