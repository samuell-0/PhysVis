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
        float* getVertices(const char* path_to_model);
    public:
        static Mesh** meshs;
        Mesh(const float* vertices, const int* indices, int count_of_each_virtex_, int count_vertices, int count_triangles);
        Mesh(const char* objPath);
        void Pointer(GLint size, GLenum type);
        void ElemDraw();
        void ArrDraw();
        void AddMesh(int index); // diff from the index array!
};