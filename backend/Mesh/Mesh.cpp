#include "Mesh.h"
#include <cstdint>
#include <string.h>

FreeList Mesh::meshFreelist(sizeof(Mesh), MAX_MESH_COUNT);
unsigned short int Mesh::meshCount = 0;

Mesh::~Mesh() {
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &normVBO);
    glDeleteBuffers(1, &EBO);
    glDeleteVertexArrays(1, &VAO);
}
void Mesh::Delete() {
    this->~Mesh();
    Mesh::meshFreelist.Free(this);
    Mesh::meshCount--;
}
template<typename IndexType>
Mesh::Mesh(const char* label_, const float* positions, const float* normals, const IndexType* indices, 
           unsigned int _vertices_size, unsigned int normCount, unsigned int idxCount, IndicesType indexEnum)
    : index(0), place(0), vertices_size(_vertices_size), indicesCount(idxCount), indicesType(indexEnum), localMeshPos(glm::vec3(0.0f)) {
    strncpy(label, label_, sizeof(label)-1);
    label[sizeof(label)-1] = '\0';
    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);

    // Position buffer
    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, _vertices_size * 3 * sizeof(float), positions, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, (void*)0);
    glEnableVertexAttribArray(0);

    // Normal buffer
    glGenBuffers(1, &normVBO);
    glBindBuffer(GL_ARRAY_BUFFER, normVBO);
    glBufferData(GL_ARRAY_BUFFER, normCount * 3 * sizeof(float), normals, GL_STATIC_DRAW);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 0, (void*)0);
    glEnableVertexAttribArray(1);

    // Index buffer
    glGenBuffers(1, &EBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, idxCount * sizeof(IndexType), indices, GL_STATIC_DRAW);
    meshIndex = Mesh::meshCount++;
}
Mesh::Mesh(const char* label_, const float* vertices, const unsigned int* indices, unsigned int _vertices_size, unsigned int count_indices, uint8_t _stride)
    : stride(_stride), index(0), place(0), vertices_size(_vertices_size), indicesCount(count_indices), localMeshPos(glm::vec3(0.0f)), indicesType(IndicesType::UInt) {
    strncpy(label, label_, sizeof(label)-1);
    label[sizeof(label)-1] = '\0';
    // Generate VAO, VBO, and EBO
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    // Bind VAO first to capture all subsequent buffer bindings
    glBindVertexArray(VAO);

    // Setup VBO
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, vertices_size * sizeof(float), vertices, GL_STATIC_DRAW);

    // Setup EBO *after* VAO is bound
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indicesCount * sizeof(unsigned int), indices, GL_STATIC_DRAW);

    // Unbind VAO to avoid accidental modifications
    glBindVertexArray(0);

    meshIndex = Mesh::meshCount++;
}
Mesh::Mesh(const char* label_, const float* vertices, unsigned int _vertices_size, uint8_t _stride)
    :stride(_stride), index(0), place(0), vertices_size(_vertices_size), indicesCount(0), localMeshPos(glm::vec3(0.0f)) {
    strncpy(label, label_, sizeof(label)-1);
    label[sizeof(label)-1] = '\0';
    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, _vertices_size * sizeof(float), vertices, GL_STATIC_DRAW);

    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);
    meshIndex = Mesh::meshCount++;
}
void Mesh::_ArrDraw() const{
    GLenum err;
    while ((err = glGetError()) != GL_NO_ERROR){//FIXME: on loop
        logCallBack(">GL error: " + std::to_string(err) + "\n");
    }
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBindVertexArray(VAO);
    glDrawArrays(GL_TRIANGLES, 0, vertices_size);
}

void Mesh::_ElemDraw() const {
    GLenum err;
    while ((err = glGetError()) != GL_NO_ERROR){
        logCallBack(">GL error: " + std::to_string(err) + "\n");
    }
    glBindVertexArray(VAO);
    // glBindBuffer(GL_ARRAY_BUFFER, VBO);
    // glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glDrawElements(GL_TRIANGLES, indicesCount, indicesType, nullptr);

}

void Mesh::Draw() const{
    if (indicesType == GL_UNSIGNED_INT || indicesType == GL_UNSIGNED_SHORT) 
        _ElemDraw();
    else 
        _ArrDraw();
}

void Mesh::Pointer(int size) {
    glBindVertexArray(VAO);
    glVertexAttribPointer(index, size, GL_FLOAT, GL_FALSE, stride * sizeof(float), (void*)(uintptr_t)place);
    glEnableVertexAttribArray(index);
    index++;
    place += size * sizeof(float);
    glBindVertexArray(0);
}
// Explicit template instantiations
template Mesh::Mesh(const char* label_, const float*, const float*, const uint16_t*, unsigned int, unsigned int, unsigned int, IndicesType);
template Mesh::Mesh(const char* label_, const float*, const float*, const uint32_t*, unsigned int, unsigned int, unsigned int, IndicesType);