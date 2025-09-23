#pragma once
#include "Mesh/Mesh.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>
#include "Camera/Camera.h"
#include "Shader/Shader.h"
#include "Utility/utility.h"
#include <cstdint>
#define MAX_CHILDREN_COUNT 10
#define MAX_RENDABLES_COUNT 20
#define MAX_NODES_COUNT 100
//should always be created by new(place)
class WindowSDL;
struct RenderItem {
    glm::mat4 worldTransform; // 64 bytes
    Mesh*     mesh;           //  8 bytes (align 8)
    glm::vec3 color;          // 12 bytes
    uint8_t   shaderIndex;    //  1 byte
    // Add more if needed, e.g., for picking or custom props
};

class SceneNode{
    public:
        glm::mat4 worldTransform; // The matrix we use to transform the node in the world
        glm::quat localOrientation;
        char label[64];
        glm::vec3 localScale;
        glm::vec3 localPos;
        glm::vec3 color;
        unsigned int id;
        Mesh* mesh;
        SceneNode* parentNode;
        SceneNode* children[MAX_CHILDREN_COUNT];
        unsigned int childrenCount;
        bool show;

        static FreeList nodeFreelist;
        static unsigned int pickingFBO;
        static unsigned int pickingTexture;
        static unsigned int depthRBO;
        static SceneNode* root;
        static SceneNode* selectedNode;
        // static RenderItem (*frontBuffer)[MAX_RENDABLES_COUNT];
        // static RenderItem (*backBuffer)[MAX_RENDABLES_COUNT];
        static std::unordered_map<unsigned int, RenderItem>* frontBuffer;
        static std::unordered_map<unsigned int, RenderItem>*  backBuffer;

        SceneNode(const char* label_ = "label_ me", Mesh* mesh_ = NULL, SceneNode* parent_ = selectedNode, glm::vec3 color_ = glm::vec3(1, 1, 1));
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
        static unsigned int  DecodeColor(int r, int g, int b);
        void _ChangeSelectedState(bool _selected);
        u_int8_t shaderIndex;
        static void Close();
    protected:
        void draw() const;
};
