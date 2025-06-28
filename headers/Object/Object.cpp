#include "Object.h"
#include <glad/glad.h>
#include <iostream>
Object::Object(const float* vertices, int size, int count): index(0), place(0), count(count)
{
    Stride(vertices, size);

    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, stride*count, vertices, GL_STATIC_DRAW);

    std::cout << "size of v: " << stride*count << std::endl;

    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);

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