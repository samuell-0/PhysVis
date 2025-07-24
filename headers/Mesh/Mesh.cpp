#include "Mesh.h"
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <fstream>
#include <iostream>

Mesh::Mesh(const float* vertices, const int* indices, int count_of_each_virtex_, int count_vertices, int count_triangles):
index(0), place(0), count_triangles(count_triangles), count_vertices(count_vertices)
{
    stride = count_of_each_virtex_ * sizeof(float);

    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, stride*count_vertices, vertices, GL_STATIC_DRAW);

    if (indices != nullptr && count_triangles > 0) {
        glGenBuffers(1, &EBO);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, count_triangles * 12, indices, GL_STATIC_DRAW);
    }

    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);
}
// Mesh::Mesh(const char* objPath){}
Mesh** Mesh::meshs = new Mesh*[20];
// float* Mesh::getVertices(const char* path_to_model){
//     char data[2];
//     std::fstream f;
//     f.open(path_to_model, std::ios::in);
// }
void Mesh::ArrDraw()
{
    GLenum err;
    while ((err = glGetError()) != GL_NO_ERROR) std::cout << "GL error: " << err << std::endl;
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBindVertexArray(VAO);
    glDrawArrays(GL_TRIANGLES, 0, count_vertices);
}
void Mesh::ElemDraw()
{
    GLenum err;
    while ((err = glGetError()) != GL_NO_ERROR) std::cout << "GL error: " << err << std::endl;
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBindVertexArray(VAO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glDrawElements(GL_TRIANGLES, count_triangles*3, GL_UNSIGNED_INT, nullptr);
}
void Mesh::Pointer(GLint size, GLenum type){
    glVertexAttribPointer(index, size, type, GL_FALSE, stride, (void*)(uintptr_t)place);
    glEnableVertexAttribArray(index);

    index++;
    this->place = this->place + size*sizeof(type);
}
void Mesh::AddMesh(int index){
    meshs[index] = this;
}
