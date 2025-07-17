#pragma once
#include <glad/glad.h>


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
        static Mesh* meshs[];
    public:
        Mesh(const float* vertices, const int* indices, int size, int count_vertices, int count_triangles);
        ~Mesh(void);
        void Pointer(GLint size, GLenum type);
        void ElemDraw();
        void ArrDraw();
        Mesh* GetMesh(int index) const; // diff from the index array!
        
        void AddMesh(int index); // diff from the index array!
};