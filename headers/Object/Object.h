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
        unsigned int place1;
        unsigned int index1;
        unsigned int VAO;
        unsigned int VBO;
        unsigned int EBO;
        void Stride(const float* vertices, int size);
    public:
        Object(const float* vertices, int size);
        void Pointer(GLint size, GLenum type);
        void ElemDraw(int count, int* indecies);
        void ArrDraw(int count);
        
};