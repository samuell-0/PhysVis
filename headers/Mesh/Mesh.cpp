#include "Mesh.h"
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <fstream>
#include <iostream>
#include <sstream>
#include <algorithm>
#include  <memory.h>

Mesh::Mesh(const float* vertices, const int* indices, int count_of_each_virtex_, int count_vertices, int count_triangles):
index(0), place(0), count_triangles(count_triangles), count_vertices(count_vertices)
{
    stride = count_of_each_virtex_ * sizeof(float);

    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, stride*count_vertices, vertices, GL_STATIC_DRAW);
    memcpy;

    if (indices != nullptr && count_triangles > 0) {
        glGenBuffers(1, &EBO);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, count_triangles * 12, indices, GL_STATIC_DRAW);
    }

    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);
}
void Mesh::_Load(float* _pos, float* _normal, float* _tex, int* _indices, const char* path){
    int v, n, t, i;
    std::ifstream file(path, std::ios::in);// Bus error
    if (!file.is_open()) {
        std::cerr << "Failed to open file: " << path << "\n";
    }
    std::string line;
    while (std::getline(file, line)){
        std::istringstream ss(line);
        std::string prefix;
        ss >> prefix;
        if (prefix == "v") {
            ss >> _pos[v++] >> _pos[v++] >> _pos[v++];
        } else if (prefix == "vt") {
            ss >> _tex[t++] >> _tex[t++] >> _tex[t++];
        } else if (prefix == "vn") {
            ss >> _normal[n++] >> _normal[n++] >> _normal[n++];
        }else if (prefix == "f") {
            std::string vert;
            for (int j = 0; j < 4; ++j) {
                ss >> vert;
                std::replace(vert.begin(), vert.end(), '/', ' ');
                std::istringstream vss(vert);
                vss >> _indices[i++] >> _indices[i++] >> _indices[i++];
            }
        }
    }
    file.close();
}
Mesh::Mesh(const char* objPath){
    int vertexCount, texcoordCount, normalCount, faceCount;
    _Count(objPath, vertexCount, texcoordCount, normalCount, faceCount);
    float pos[vertexCount], normal[normalCount], tex[texcoordCount];
    int indices[faceCount * 3];

    _Load(pos, normal, tex, indices, objPath);
    for (int i = 0; i < vertexCount; ++i) {pos[i] /= 300; std::cout << pos[i] << std::endl;}
    
    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, (sizeof(pos)+ sizeof(indices) + sizeof(normal) + sizeof(tex) ), NULL, GL_STATIC_DRAW);
    glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(pos), pos);
    glBufferSubData(GL_ARRAY_BUFFER, 1, sizeof(pos) + sizeof(normal), normal);
    glBufferSubData(GL_ARRAY_BUFFER, 2, sizeof(pos) + sizeof(normal) + sizeof(tex), tex);
    if (indices != nullptr) {
        glGenBuffers(1, &EBO);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);
    }

    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);
    glVertexAttribPointer(0, sizeof(pos), GL_FLOAT, GL_FALSE, sizeof(float)*(9), (void*)(uintptr_t)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, sizeof(normal), GL_FLOAT, GL_FALSE, sizeof(float)*(9), (void*)(uintptr_t)3);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(2, sizeof(tex), GL_FLOAT, GL_FALSE, sizeof(float)*(9), (void*)(uintptr_t)6);
    glEnableVertexAttribArray(2);
}
Mesh** Mesh::meshs = new Mesh*[20];

void Mesh::_Count(const char* path, int& vertexCount, int& texcoordCount, int& normalCount, int& faceCount){
    FILE* file = fopen(path, "r");
    if (!file){
        std::cerr << "failed to open mesh file" << std::endl;
        return;
    }
    char line[256]; //a guess of what one line should not exceed!
    while(fgets(line, sizeof(line), file)){
        if   (line[0] == 'v' && line[1] == ' ' )   vertexCount++;
        else if(line[0] == 'v' && line[1] == 't' ) texcoordCount++;
        else if(line[0] == 'v' && line[1] == 'n' ) normalCount++;
        else if(line[0] == 'f' && line[1] == ' ' ) faceCount++;
        }
    fclose(file);
    vertexCount  *= 3;
    texcoordCount *= 3;
    normalCount *= 3;
    faceCount *= 4;
}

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
