#include "Mesh.h"
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <fstream>
#include <iostream>
#include <sstream>
#include <algorithm>
#include  <memory.h>
Mesh::~Mesh() {
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);
    glDeleteVertexArrays(1, &VAO);
}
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
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(int) * count_triangles * 3, indices, GL_STATIC_DRAW);
    }

    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);
}
void Mesh::_LoadOBJ(float* _pos, float* norm, VertexKey* _vertexKeys, const char* path){
    int v = 0, n = 0, t = 0, i = 0;
    std::ifstream file(path, std::ios::in);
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
        } else if (prefix == "vn") {
            ss >> norm[n++] >> norm[n++] >> norm[n++];
        }else if (prefix == "f") {
            std::string vert;
            VertexKey quadVerts[4];
            for (int j = 0; j < 4; ++j) {
                ss >> vert;
                std::replace(vert.begin(), vert.end(), '/', ' ');
                std::istringstream vss(vert);
                float skip;
                vss >> quadVerts[j].v >> skip >> quadVerts[j].vn;
            }

            _vertexKeys[i++] = quadVerts[0];
            _vertexKeys[i++] = quadVerts[1];
            _vertexKeys[i++] = quadVerts[2];

            _vertexKeys[i++] = quadVerts[0];
            _vertexKeys[i++] = quadVerts[2];
            _vertexKeys[i++] = quadVerts[3];

        }
    }
    file.close();
}
int Mesh::_GetIndex(VertexKey& key, VertexKey* _seen, int seen_count) {
    for (int i = 0; i < seen_count; ++i) {
        if (_seen[i].v == key.v && _seen[i].vn == key.vn) {
            return i;
        }
    }
    return -1;
}
Mesh::Mesh(const char* objPath){
    int _posCount, _normalCount, faceCount;
    _Count(objPath, _posCount, _normalCount, faceCount);
    std::cout << "pos: " << _posCount << " face: " << faceCount * 6 << std::endl;
    std::cout << "loss: " << (faceCount * 6 * 100) / (_posCount) << "%" << std::endl;
    float* pos    = new float[_posCount * 3];
    float* normal = new float[_normalCount * 3];

    VertexKey* _Vertices = new VertexKey[faceCount * 6];
    VertexKey* _Seen     = new VertexKey[faceCount * 4]; // We would've used_posCount if no two d/f vertices share the same Position
    int*       indices   = new int[faceCount * 6];

    int _seenCount = 0;

    int _indexCount = 0;
    
    float* _pos    = new float[_posCount * 3];// Using _posCount Because it is the number of unique vertices since not two vertices share one position
    float* _normal = new float[_posCount * 3];// And sence we don't multiple vertices with the same position, we can use _posCount

    _LoadOBJ(pos, normal, _Vertices, objPath);
    for (int i = 0; i < faceCount * 6; ++i) {
        int index = _GetIndex(_Vertices[i], _Seen, _seenCount);
        if (index != -1) {
            // Already seen → reuse
            std::cout << "_indexCount: " << _indexCount << " faceCount * 4: " << faceCount * 4 << std::endl;
            indices[_indexCount++] = index;
        } else {
            // New unique vertex
            int v_idx  = _Vertices[i].v - 1;
            int vn_idx = _Vertices[i].vn - 1;

            _pos[_seenCount * 3 + 0] = pos[v_idx * 3 + 0];
            _pos[_seenCount * 3 + 1] = pos[v_idx * 3 + 1];
            _pos[_seenCount * 3 + 2] = pos[v_idx * 3 + 2];

            _normal[_seenCount * 3 + 0] = normal[vn_idx * 3 + 0];
            _normal[_seenCount * 3 + 1] = normal[vn_idx * 3 + 1];
            _normal[_seenCount * 3 + 2] = normal[vn_idx * 3 + 2];


            indices[_indexCount++] = _seenCount;
            // std::cout << "_seenCount: " << _seenCount << "_posCount: " << _posCount << std::endl;
            // we are getting _seenCount being greater than _posCount, which is not expected
            _Seen[_seenCount++] = _Vertices[i];
        }
    }
    std::cout << "seen: " << _seenCount << std::endl;
    delete[] pos;
    delete[] normal;

    delete[] _Vertices;
    delete[] _Seen;

    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);

    if (indices != nullptr) {
        glGenBuffers(1, &EBO);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(int) * _indexCount, indices, GL_STATIC_DRAW);
    }

    GLuint posVBO, normVBO;

    glGenBuffers(1, &posVBO);
    glBindBuffer(GL_ARRAY_BUFFER, posVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(float) * _posCount * 3, _pos, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, (void*)0);
    glEnableVertexAttribArray(0);

    glGenBuffers(1, &normVBO);
    glBindBuffer(GL_ARRAY_BUFFER, normVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(float) * _normalCount * 3, _normal, GL_STATIC_DRAW);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 0, (void*)0);
    glEnableVertexAttribArray(1);

    count_indices = _indexCount;
    
    delete[] indices  ;

    delete[] _pos;
    delete[] _normal;
}
Mesh** Mesh::meshs = new Mesh*[20];

void Mesh::_Count(const char* path, int& _posCount, int& _normalCount, int& _faceCount){

    _posCount = 0;
    _normalCount = 0;
    _faceCount = 0;

    FILE* file = fopen(path, "r");
    if (!file){
        std::cerr << "failed to open mesh file" << std::endl;
        return;
    }
    char line[256]; //a guess of what one line should not exceed!
    while(fgets(line, sizeof(line), file)){
        if   (line[0] == 'v' && line[1] == ' ' )   _posCount++;
        else if(line[0] == 'v' && line[1] == 'n' ) _normalCount++;
        else if(line[0] == 'f' && line[1] == ' ' ) _faceCount ++;
    }
    fclose(file);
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
    // glBindBuffer(GL_ARRAY_BUFFER, VBO);
    // glBindVertexArray(VAO);
    glBindVertexArray(VAO); // ✅ all attribute and index bindings are remembered here
    // glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glDrawElements(GL_TRIANGLES, count_indices, GL_UNSIGNED_INT, nullptr);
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
