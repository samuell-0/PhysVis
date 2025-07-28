#pragma once
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "Shader/Shader.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <algorithm>
#include  <memory.h>
#include <unordered_map>

class Mesh
{
    private:
        unsigned int stride;
        unsigned int place;
        unsigned int index;
        unsigned int count_vertices;
        unsigned int count_triangles;
        unsigned int count_indices;
        unsigned int VAO;
        unsigned int VBO;
        unsigned int EBO;
        unsigned int ID;
        float* getVertices(const char* path_to_model);
    public:
        struct VertexKey{
            int v, vn;
            bool operator==(const VertexKey& other) const {
                return v == other.v && vn == other.vn;
            }
        };
        static Mesh** meshs;
        Mesh(const float* vertices, const int* indices, int count_of_each_virtex_, int count_vertices, int count_triangles);
        Mesh(const char* objPath);
        ~Mesh();
        int _GetIndex(VertexKey& key, VertexKey* _seen, int seen_count);
        void _LoadOBJ(float* _pos, float* _normal, VertexKey* _indices, const char* path);
        void _Count(const char* path, int& vertexCount, int& normalCount, int& faceCount);
        void Pointer(GLint size, GLenum type);
        void ElemDraw();
        void ArrDraw();
        void AddMesh(int index); // diff from the index array!
};

namespace std {
    template <>
    struct hash<Mesh::VertexKey> {
        std::size_t operator()(const Mesh::VertexKey& k) const {
            return (std::hash<int>()(k.v)) ^ (std::hash<int>()(k.vn) << 1);
        }
    };
}