#include "Mesh.h"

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
Mesh::Mesh(const char* name, const float* positions, const float* normals, const IndexType* indices, 
           unsigned int vert_count, unsigned int normCount, unsigned int idxCount, unsigned int indexEnum)
    : meshName(name), index(0), place(0), vertices_size(vert_count), indicesCount(idxCount), _indexEnum(indexEnum), localMeshPos(glm::vec3(0.0f)) {
    
    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);

    // Position buffer
    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, vert_count * 3 * sizeof(float), positions, GL_STATIC_DRAW);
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
Mesh::Mesh(const char* name, const float* vertices, const unsigned int* indices,
           unsigned int _vertices_size, unsigned int count_indices)
    : meshName(name), index(0), place(0), vertices_size(_vertices_size), indicesCount(count_indices), _indexEnum(GL_UNSIGNED_INT), localMeshPos(glm::vec3(0.0f)) {

    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, vertices_size * sizeof(float), vertices, GL_STATIC_DRAW);

    glGenBuffers(1, &EBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(int) * count_indices, indices, GL_STATIC_DRAW);

    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);
    meshIndex = Mesh::meshCount++;
}
Mesh::Mesh(const char* name, const float* vertices, unsigned int count_per_vertex, 
           unsigned int vert_count)
    : meshName(name), index(0), place(0), vertices_size(vert_count), _indexEnum(0), indicesCount(0), localMeshPos(glm::vec3(0.0f)) {
    stride = count_per_vertex * sizeof(float);

    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, stride * vert_count, vertices, GL_STATIC_DRAW);

    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);
    meshIndex = Mesh::meshCount++;
}
void Mesh::_ArrDraw() const{
    GLenum err;// TOLOG
    while ((err = glGetError()) != GL_NO_ERROR) std::cout << "GL error: " << err << std::endl;
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBindVertexArray(VAO);
    glDrawArrays(GL_TRIANGLES, 0, vertices_size);
}

void Mesh::_ElemDraw() const{
    GLenum err;// TOLOG
    while ((err = glGetError()) != GL_NO_ERROR) std::cout << "GL error: " << err << std::endl;
    glBindVertexArray(VAO);
    glDrawElements(GL_TRIANGLES, indicesCount, _indexEnum, nullptr);
}

void Mesh::Draw() const{
    if (_indexEnum == GL_UNSIGNED_INT || _indexEnum == GL_UNSIGNED_SHORT) 
        _ElemDraw();
    else 
        _ArrDraw();
}

void Mesh::Pointer(int size) {
    glVertexAttribPointer(index, size, GL_FLOAT, GL_FALSE, stride, (void*)(uintptr_t)place);
    glEnableVertexAttribArray(index);
    index++;
    place += size * sizeof(float);
}
// Explicit template instantiations
template Mesh::Mesh(const char* name, const float*, const float*, const uint16_t*, unsigned int, unsigned int, unsigned int, unsigned int);
template Mesh::Mesh(const char* name, const float*, const float*, const uint32_t*, unsigned int, unsigned int, unsigned int, unsigned int);