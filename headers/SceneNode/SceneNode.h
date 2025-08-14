#pragma once
#include "Mesh/Mesh.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>
#include "Camera/Camera.h"
#include "Shader/Shader.h"
#define MAX_CHILDREN_COUNT 10
//should always be created by new

class SceneNode{
    protected:        
        glm::mat4 worldTransform; // the matrix the same as the parent node
    public:
        int id;
        bool selected;
        Mesh* mesh;
        glm::vec3 modalScale;
        glm::quat modalOrientation;
        glm::vec3 modalPos;
        glm::vec3 color;
        SceneNode* parentNode;
        SceneNode* children[MAX_CHILDREN_COUNT];
        int childrenCount;
        const char* label;
        static unsigned int pickingFBO;
        static unsigned int pickingTexture;
        static unsigned int depthRBO;
        static SceneNode* root;
        static SceneNode* selectedNode;
        static SceneNode* CreateRootNode(int width, int height);

        SceneNode(const char* label_ = "name me", Mesh* mesh_ = NULL, glm::vec3 color_ = glm::vec4(1, 1, 1, 1), SceneNode* parent_ = selectedNode);
        ~SceneNode();
        void Update(int index = -1);
        void _Draw(int shader_index);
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
        glm::mat4   GetTransform() const;
        int*        GetChildrenCount() {return &childrenCount;}
        glm::vec3   GetEncodedColor() const;
        static int  DecodeColor(int r, int g, int b);
        void _ChangeSelectedState(bool _selected);

        static Shader* pickerShader;
        static void Close();
};
