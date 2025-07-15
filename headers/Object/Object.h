#pragma once
#include <string>
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "Shader/Shader.h"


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
        unsigned int ID;
        bool scaled = false;
        glm::vec4 Pos = glm::vec4(0.0f, 0.0f, 0.0f, 1.0f);
        glm::vec3 EncodedColor;
        glm::mat4 Model = glm::mat4(1.0f);
        void Stride(const float* vertices, int size);
    public:
        static Shader* CurrShader;
        static Object** objects;
        static int objectCount;
        static int Size;

        Object(const float* vertices, const int* indices, int size, int count_vertices, int count_triangles);
        void Pointer(GLint size, GLenum type);
        void ElemDraw();
        void ArrDraw();
        Object& Traslate(const glm::vec3 newpos);
        Object& Scale(const glm::vec3 scale);
        Object& Rotate(float angle, const glm::vec3& axis);
        Shader* GetShader();
        void EncodeColor();
        int GetID();
        glm::vec3 GetEncodedColor() const;
        int static GetDecodedID(int red, int green, int blue);
        glm::mat4 GetModel() const;
        glm::vec4 getPos() const;
        
        void AddObject(Object* obj);
        void RemoveObject(Object* obj);
        Object* GetObject(int index) const;
        int GetObjectCount() const;

        void ResizeObjectCount();
};