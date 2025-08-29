#pragma once
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <fstream>
#include <iostream>
#include <sstream>
#include "Utility/utility.h"
#define MAX_MESH_COUNT 50
//should always be created by new
class Mesh {
private:
    unsigned int stride;
    unsigned int place;
    unsigned int index;

    unsigned int VAO;
    unsigned int VBO;
    unsigned int EBO;
    unsigned int normVBO;
    int _indexEnum;
public:
    glm::vec3 localMeshPos;
    unsigned int vertices_size;
    unsigned int indicesCount;
    unsigned short int meshIndex;
    const char* meshName;

    static unsigned short int meshCount;
    static FreeList meshFreelist;
    Mesh(const char* name, const float* vertices, const unsigned int* indices, unsigned int _vertices_size, unsigned int count_triangles);
    Mesh(const char* name, const float* vertices, unsigned int count_per_vertex, unsigned int vert_count);
    template<typename IndexType>
    Mesh(const char* name, const float* positions, const float* normals, const IndexType* indices, unsigned int vert_count, unsigned int normCount, unsigned int idxCount, unsigned int indexEnum = 0);
    ~Mesh();
    void Delete();
    void Pointer(int size);
    void _ElemDraw() const;
    void _ArrDraw() const;
    void Draw() const;

};