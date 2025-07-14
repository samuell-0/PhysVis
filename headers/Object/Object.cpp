#include "Object.h"
#include <glad/glad.h>
#include <iostream>
#include "Object.h"

Object::Object(const float* vertices, const int* indices, int size, int count_vertices, int count_triangles, Shader* privateshader):
index(0), place(0), count_triangles(count_triangles), count_vertices(count_vertices), PrivateShader(privateshader)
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
    objects[objectCount] = this;
    objectCount++;
    std::cout << "Object Count: " << objectCount << std::endl;


}
Shader* Object::CurrShader = nullptr;
int Object::objectCount = 0;
int Object::Size = 100;
Object**  Object::objects = new Object*[Object::Size];

Shader* Object::GetShader(){
    return PrivateShader;
}
void Object::ArrDraw(bool usePrivate)
{
    if (PrivateShader != CurrShader && usePrivate){
        PrivateShader->use();
    }
    PrivateShader->setmat4("Model", Model);
    if (scaled){
        PrivateShader->setmat3("NormalMatrix", glm::transpose(glm::inverse(glm::mat3(Model))));
    }
    else{
        PrivateShader->setmat3("NormalMatrix", glm::mat3(1.0f));
    }
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBindVertexArray(VAO);
    glDrawArrays(GL_TRIANGLES, 0, count_vertices);
}
void Object::ElemDraw(bool usePrivate)
{
    if (PrivateShader != CurrShader && usePrivate){
        PrivateShader->use();
    }
    if (scaled){
        PrivateShader->setmat3("NormalMatrix", glm::transpose(glm::inverse(glm::mat3(Model))));
    }
    else{
        PrivateShader->setmat3("NormalMatrix", glm::mat3(1.0f));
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
glm::vec4 Object::getPos() const{
    return Pos;
};
Object& Object::Traslate(const glm::vec3 Translation){
    Model = glm::translate(Model, Translation) * Model;
    Pos = Model * Pos;
    return *this;
};
Object& Object::Scale(const glm::vec3 scale){
    scaled = true;
    Model = glm::scale(Model, scale) * Model;
    return *this;
};
Object& Object::Rotate(float angle, const glm::vec3& axis){
    Model = glm::rotate(Model, glm::radians(angle), axis) * Model;
    return *this;
};

glm::vec3 Object::GetEncodeIDToColor() const{
    return glm::vec3(200, 200, 200);
}
glm::mat4 Object::GetModel() const{
    return this->Model;
}

void Object::AddObject(Object* obj){}
void Object::RemoveObject(Object* obj){}
Object* Object::GetObject(int index) const{
    return objects[index];
}
int Object::GetObjectCount() const{
    return objectCount;
}
