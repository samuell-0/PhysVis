#include "Mesh.h"
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <iostream>

Mesh::Mesh(const float* vertices, const int* indices, int size, int count_vertices, int count_triangles):
index(0), place(0), count_triangles(count_triangles), count_vertices(count_vertices)
{
    Stride(vertices, size);

    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, stride*count_vertices, vertices, GL_STATIC_DRAW);

    glGenBuffers(1, &EBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, count_triangles*12, indices, GL_STATIC_DRAW);

    // std::cout << "size of v: " << stride*count_vertices << std::endl;

    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);    


}
void Mesh::ArrDraw()
{
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBindVertexArray(VAO);
    glDrawArrays(GL_TRIANGLES, 0, count_vertices);
}
void Mesh::ElemDraw()
{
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
void Mesh::Stride(const float* vertices, int size){
    int i = 0;
    stride = 0;
    while (i < size){
        stride = stride + sizeof(vertices[i]);
        i++;
    }
}

Mesh* Mesh::GetMesh(int index) const{
    return meshs[index];
}

void Mesh::AddMesh(int index){
    meshs[index] = this;
}