#pragma once
#include <string>
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "Shader/shader.h"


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
        glm::mat4 Model;
        void Stride(const float* vertices, int size);
    public:
        Object(const float* vertices, const int* indices, int size, int count_vertices, int count_triangles);
        void Pointer(GLint size, GLenum type);
        void ElemDraw(Shader& shaderprogram, bool changeprogram = false);
        void ArrDraw(Shader& shaderprogram, bool changeprogram = false);
        void SetModel(const glm::mat4& Model);
        
};