#include "Mesh.h"

Mesh* Mesh::meshes[MAX_MESH_COUNT] = { nullptr };
int Mesh::meshCount = 0;

Mesh::~Mesh() {
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &normVBO);
    glDeleteBuffers(1, &EBO);
    glDeleteVertexArrays(1, &VAO);
    meshes[meshIndex] = nullptr;
}

template<typename IndexType>
Mesh::Mesh(const char* name, const float* positions, const float* normals, const IndexType* indices, 
           int posCount, int normCount, int idxCount, int indexEnum)
    : meshName(name), index(0), place(0), positionsCount(posCount), indicesCount(idxCount), _indexEnum(indexEnum), localMeshPos(glm::vec3(0.0f)) {
    
    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);

    // Position buffer
    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, posCount * 3 * sizeof(float), positions, GL_STATIC_DRAW);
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
    AddMesh();
}
Mesh::Mesh(const char* name, const float* vertices, const int* indices, int count_of_each_vertex_, 
           int posCount, int count_triangles)
    : meshName(name), index(0), place(0), positionsCount(posCount), indicesCount(count_triangles * 3), _indexEnum(GL_UNSIGNED_INT), localMeshPos(glm::vec3(0.0f)) {
    stride = count_of_each_vertex_ * sizeof(float);

    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, stride * posCount, vertices, GL_STATIC_DRAW);

    glGenBuffers(1, &EBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(int) * count_triangles * 3, indices, GL_STATIC_DRAW);

    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);
    AddMesh();
}
Mesh::Mesh(const char* name, const float* vertices, int count_of_each_vertex_, 
           int posCount)
    : meshName(name), index(0), place(0), positionsCount(posCount), _indexEnum(0), indicesCount(0), localMeshPos(glm::vec3(0.0f)) {
    stride = count_of_each_vertex_ * sizeof(float);

    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, stride * posCount, vertices, GL_STATIC_DRAW);

    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);
    AddMesh();
}
void Mesh::_ArrDraw() const{
    GLenum err;// TOLOG
    while ((err = glGetError()) != GL_NO_ERROR) std::cout << "GL error: " << err << std::endl;
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBindVertexArray(VAO);
    glDrawArrays(GL_TRIANGLES, 0, positionsCount);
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

void Mesh::AddMesh() {
    meshes[meshCount] = this;
    meshIndex = meshCount;
    meshCount++;
}
void Mesh::Close() {
    for (int i = 0; i < meshCount; ++i) {
        if (meshes[i]) {
            delete meshes[i];
            meshes[i] = nullptr;
        }
    }
}
// Explicit template instantiations
template Mesh::Mesh(const char* name, const float*, const float*, const uint16_t*, int, int, int, int);
template Mesh::Mesh(const char* name, const float*, const float*, const uint32_t*, int, int, int, int);
template Mesh::Mesh(const char* name, const float*, const float*, const int*, int, int, int, int);