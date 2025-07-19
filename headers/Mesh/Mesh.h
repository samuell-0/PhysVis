#pragma once
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "Shader/Shader.h"

class Mesh
{
    private:
        unsigned int stride;
        unsigned int place;
        unsigned int index;
        unsigned int count_vertices;
        unsigned int count_triangles;
        unsigned int VAO;
        unsigned int VBO;
        unsigned int EBO;
        unsigned int ID;
        void Stride(const float* vertices, int size);
    public:
        static Mesh** meshs;
        Mesh(const float* vertices, const int* indices, int size, int count_vertices, int count_triangles);
        Mesh(const std::string& objPath);
        void Pointer(GLint size, GLenum type);
        void ElemDraw();
        void ArrDraw();
        void AddMesh(int index); // diff from the index array!
};