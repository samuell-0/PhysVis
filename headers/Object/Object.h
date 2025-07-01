#pragma once
#include <string>
#include <glad/glad.h>
//for now, all my objects will ahve the same vertex attribute format.
//meaning I can use the same VAO for all of them

class Object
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
        void Stride(const float* vertices, int size);
    public:
        Object(const float* vertices, const int* indices, int size, int count_vertices, int count_triangles);
        void Pointer(GLint size, GLenum type);
        void ElemDraw();
        void ArrDraw();
        
};