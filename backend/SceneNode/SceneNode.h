#pragma once
#include "Mesh/Mesh.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>
#include "Camera/Camera.h"
#include "Shader/Shader.h"
#include "Utility/utility.h"
#define MAX_CHILDREN_COUNT 10
#define MAX_RENDABLES_COUNT 20
#define MAX_NODES_COUNT 100
//should always be created by new(place)
class WindowSDL;
struct RenderItem {
    Mesh* mesh;
    glm::mat4 worldTransform;
    glm::vec3 color;
    int shaderIndex;
    // Add more if needed, e.g., for picking or custom props
};
class SceneNode{
    public:
        glm::mat4 worldTransform; // The matrix we use to transform the node in the world
        int id;
        bool show;
        Mesh* mesh;
        glm::vec3 localScale;
        glm::quat localOrientation;
        glm::vec3 localPos;
        glm::vec3 color;
        SceneNode* parentNode;
        SceneNode* children[MAX_CHILDREN_COUNT];
        int childrenCount;
        char label[21];// FIXME: Wasted time and should be better
        static unsigned int pickingFBO;
        static unsigned int pickingTexture;
        static unsigned int depthRBO;
        static SceneNode* root;
        static SceneNode* selectedNode;
        static RenderItem (*frontBuffer)[MAX_RENDABLES_COUNT];
        static RenderItem (*backBuffer)[MAX_RENDABLES_COUNT];
        static FreeList nodeFreelist;

        SceneNode(const char* label_ = "name me", Mesh* mesh_ = NULL, SceneNode* parent_ = selectedNode, glm::vec3 color_ = glm::vec3(1, 1, 1));
        ~SceneNode();
        void Delete();
        void Update();
        void Render() const;
        void pDraw(glm::vec3 c) const;
        void pDraw() const;
        void AddChild(SceneNode* child);
        void Scale(glm::vec3 scale);
        void Scale(float uniform_scale);
        void RecursiveScale(glm::vec3 scale);
        void RecursiveScale(float uniform_scale);
        void Translate(glm::vec3 translation);
        void Rotate(float angle, glm::vec3 axis);
        glm::mat4   GetTransform() const;
        glm::vec3   GetEncodedColor() const;
        static int  DecodeColor(int r, int g, int b);
        static WindowSDL* boundWindow;
        void _ChangeSelectedState(bool _selected);
        int shaderIndex;
        static void Close();
    protected:
        void draw() const;
};
