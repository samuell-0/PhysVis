#include "Object.h"
#include <glad/glad.h>
#include <iostream>

Object::Object(const float* vertices, const int* indices, int size, int count_vertices, int count_triangles):
index(0), place(0), count_triangles(count_triangles), count_vertices(count_vertices)
{
    Stride(vertices, size);

    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, stride*count_vertices, vertices, GL_STATIC_DRAW);

    glGenBuffers(1, &EBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, count_triangles*12, indices, GL_STATIC_DRAW);

    std::cout << "size of v: " << stride*count_vertices << std::endl;

    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);

}
void Object::SetModel(const glm::mat4& Model)
{
    this->Model = Model;
}
void Object::ArrDraw(Shader& shaderprogram, bool changeprogram)
{
    if (changeprogram) {
        shaderprogram.use();
        shaderprogram.setmat4("Model", Model);
    }

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBindVertexArray(VAO);
    glDrawArrays(GL_TRIANGLES, 0, count_vertices);
}
void Object::ElemDraw(Shader& shaderprogram, bool changeprogram)
{
    if (changeprogram) {
        shaderprogram.use();
        shaderprogram.setmat4("Model", Model);
    }

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBindVertexArray(VAO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glDrawElements(GL_TRIANGLES, count_triangles*3, GL_UNSIGNED_INT, nullptr);
}
void Object::Pointer(GLint size, GLenum type){
    //std::cout << "place: " << place << " index: " << index << std::endl;
        std::cout 
      << "this = " << this->VAO
      << "  place = " << place 
      << "  index = " << index 
      << "  stride = " << stride
      << std::endl;
    glVertexAttribPointer(index, size, type, GL_FALSE, stride, (void*)(uintptr_t)place);
    glEnableVertexAttribArray(index);

    index++;
    this->place = this->place + size*sizeof(type);
}
void Object::Stride(const float* vertices, int size){
    int i = 0;
    stride = 0;
    while (i < size){
        stride = stride + sizeof(vertices[i]);
        i++;
    }
}