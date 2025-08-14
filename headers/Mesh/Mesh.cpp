#include "Mesh.h"

Mesh::~Mesh() {
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &normVBO);
    glDeleteBuffers(1, &EBO);
    glDeleteVertexArrays(1, &VAO);
    meshes[index] = nullptr; // Clear the mesh from the static array

}

template<typename IndexType>
Mesh::Mesh(const char* name, const float* positions, const float* normals, const IndexType* indices, 
           int posCount, int normCount, int idxCount, GLenum indexEnum)
    : meshName(name), index(0), place(0), positionsCount(posCount), indicesCount(idxCount), _indexEnum(indexEnum) {
    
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
    if (indices != nullptr && idxCount > 0) {
        glGenBuffers(1, &EBO);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, idxCount * sizeof(IndexType), indices, GL_STATIC_DRAW);
    }
}
Mesh::Mesh(const char* name, const float* vertices, const int* indices, int count_of_each_vertex_, 
           int posCount, int count_triangles)
    : meshName(name), index(0), place(0), positionsCount(posCount), indicesCount(count_triangles * 3), _indexEnum(GL_UNSIGNED_INT) {
    stride = count_of_each_vertex_ * sizeof(float);

    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, stride * posCount, vertices, GL_STATIC_DRAW);

    glGenBuffers(1, &EBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(int) * count_triangles * 3, indices, GL_STATIC_DRAW);

    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);
}
Mesh::Mesh(const char* name, const float* vertices, int count_of_each_vertex_, 
           int posCount)
    : meshName(name), index(0), place(0), positionsCount(posCount), _indexEnum(0) {
    stride = count_of_each_vertex_ * sizeof(float);

    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, stride * posCount, vertices, GL_STATIC_DRAW);

    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);
}
void Mesh::_ArrDraw() {
    GLenum err;
    while ((err = glGetError()) != GL_NO_ERROR) std::cout << "GL error: " << err << std::endl;
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBindVertexArray(VAO);
    glDrawArrays(GL_TRIANGLES, 0, positionsCount);
}

void Mesh::_ElemDraw() {
    GLenum err;
    while ((err = glGetError()) != GL_NO_ERROR) std::cout << "GL error: " << err << std::endl;
    glBindVertexArray(VAO);
    glDrawElements(GL_TRIANGLES, indicesCount, _indexEnum, nullptr);
}

void Mesh::Draw() {
    if (_indexEnum == GL_UNSIGNED_INT || _indexEnum == GL_UNSIGNED_SHORT) {
        std::cout << "Drawing mesh: " << meshName << " with array draw." << std::endl;
        _ElemDraw();
    } else {
        _ArrDraw();
    }
}

void Mesh::Pointer(GLint size) {
    glVertexAttribPointer(index, size, GL_FLOAT, GL_FALSE, stride, (void*)(uintptr_t)place);
    glEnableVertexAttribArray(index);
    index++;
    place += size * sizeof(float);
}

void Mesh::AddMesh(int index) {
    meshes[index] = this;
}
    void Mesh::Close() {
        for (int i = 0; i < MAX_MESH_COUNT; ++i) {
            if (meshes[i]) {
                delete meshes[i];
                meshes[i] = nullptr;
            }
        }
    }
Mesh* Mesh::meshes[MAX_MESH_COUNT] = { nullptr };

// Explicit template instantiations
template Mesh::Mesh(const char* name, const float*, const float*, const uint16_t*, int, int, int, GLenum);
template Mesh::Mesh(const char* name, const float*, const float*, const uint32_t*, int, int, int, GLenum);
template Mesh::Mesh(const char* name, const float*, const float*, const int*, int, int, int, GLenum);