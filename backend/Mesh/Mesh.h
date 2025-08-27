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
    unsigned int normVBO; // Added for normals
    int _indexEnum; // Removed -1 initialization
public:
    glm::vec3 localMeshPos;
    unsigned int positionsCount;
    unsigned int indicesCount;
    unsigned short int meshIndex;
    const char* meshName;

    static unsigned short int meshCount;
    static FreeList meshFreelist;
    Mesh(const char* name, const float* vertices, const int* indices, int count_of_each_vertex_, int posCount, int count_triangles);
    Mesh(const char* name, const float* vertices, int count_of_each_vertex_, int posCount);
    template<typename IndexType>
    Mesh(const char* name, const float* positions, const float* normals, const IndexType* indices, int posCount, int normCount, int idxCount, int indexEnum = 0);
    ~Mesh();
    void Delete();
    void Pointer(int size);
    void _ElemDraw() const;
    void _ArrDraw() const;
    void Draw() const;

};