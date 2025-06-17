#include "Object.h"
#include <glad/glad.h>
#include <iostream>
Object::Object(const float* vertices, int size)
{

    Stride(vertices, size);

    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);

    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, stride, vertices, GL_STATIC_DRAW);
}
void Object::ArrDraw(int count)
{
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBindVertexArray(VAO);
    glDrawArrays(GL_TRIANGLES, 0, count);
}
void Object::ElemDraw(int count, int* indecies)
{
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glDrawElements(GL_TRIANGLES, count, GL_UNSIGNED_INT, indecies);
}
void Object::Pointer(GLint size, GLenum type){
    std::cout << "place: " << place << std::endl;
    std::cout << "index: " << index << std::endl;
    glVertexAttribPointer(index, size, type, GL_FALSE, stride, (void*)(uintptr_t)place);
    glEnableVertexAttribArray(index);

    index++;
    place = place + size*sizeof(type);

}
void Object::Stride(const float* vertices, int size){
    index = 0;
    place = 0;
    int i = 0;
    while (i < size){
        stride = stride + sizeof(vertices[i]);
        i++;
    }
}