#pragma once
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <fstream>
#include <iostream>
#include <sstream>
#include "Utility/utility.h"
#include <cstdint>
#define MAX_MESH_COUNT 50
//should always be created by new
enum IndicesType{
    UShort = GL_UNSIGNED_SHORT,
    UInt   = GL_UNSIGNED_INT,
    NON    = 0
};
class Mesh {
private:
    uint8_t stride;
    unsigned int place;
    unsigned int index;

    unsigned int VAO;
    unsigned int VBO;
    unsigned int EBO;
    unsigned int normVBO;
    IndicesType indicesType;
    void _ElemDraw() const;
    void _ArrDraw() const;
public:
    glm::vec3 localMeshPos;
    unsigned int vertices_size;
    unsigned int indicesCount;
    unsigned short int meshIndex;
    const char* meshName;

    static unsigned short int meshCount;
    static FreeList meshFreelist;
    Mesh(const char* name, const float* vertices, const unsigned int* indices, unsigned int _vertices_size, unsigned int count_triangles, uint8_t _stride);
    Mesh(const char* name, const float* vertices, unsigned int vert_count, uint8_t stride);
    template<typename IndexType>
    Mesh(const char* name, const float* positions, const float* normals, const IndexType* indices, unsigned int vert_count, unsigned int normCount, unsigned int idxCount, IndicesType indexEnum = IndicesType::NON);
    ~Mesh();
    void Delete();
    void Pointer(int size);
    void Draw() const;

};