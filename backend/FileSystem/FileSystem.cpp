#include "Mesh/Mesh.h"
#include "FileSystem.h"
#include <sstream>
#include <iostream>
#include <fstream>
#include <algorithm>
#include <unordered_map>

void count(std::ifstream& file, unsigned int& pos_count, unsigned int& normal_count, unsigned int& uv_count, unsigned int& face_count){
    std::string line;
    char prefix[2];
    std::istringstream stream(line);
    while (std::getline(file, line)){
        stream.clear();
        stream.str(line);
        stream >> prefix;
        if (prefix == "v") pos_count++;
        if (prefix == "vn") normal_count++;
        if (prefix == "vt") uv_count ++;
        if (prefix == "f") face_count++;
    }
}
void LoadMesh_obj(const char* name, const char* filePath) {
    unsigned int pos_count, face_count, normal_count, uv_count;
    std::ifstream file(filePath, std::ios::in);
    if (!file.is_open()) {
        // TOLOG        
        std::cerr << "Failed to open file: " << filePath << "\n";
        return;
    }
    count(file, pos_count, face_count, normal_count, uv_count);

    float positions[pos_count];
    float normals[normal_count];
    float textures[uv_count];

    int count_per_vertex =6;
    float vertices[(face_count * 3) * count_per_vertex];// worst case; (vertex count) * data per vertex(pos and nomal only for now)
    unsigned int indices[face_count * 3];// known
    std::unordered_map<std::string, unsigned int> vertex_map;

    unsigned int pos_index = 0;
    unsigned int normal_index = 0;
    unsigned int tex_index = 0;

    unsigned int indices_count = 0;
    unsigned int vertex_index = 0;

    std::string line;
    char prefix[2];
    std::istringstream stream(line);
    while (std::getline(file, line)){
        stream.clear();
        stream.str(line);
        stream >> prefix;

        if (prefix == "v"){
            stream >> positions[pos_index++] >> positions[pos_index++] >> positions[pos_index++];
            if (pos_index == pos_count) {
                // TOLOG: counting error maybe
                std::cerr << "Too many vertices in file: " << filePath << "\n";
                return;
            }
        }
        else if (prefix == "vn"){
            stream >> normals[normal_index++] >> normals[normal_index++] >> normals[normal_index++];
            normal_index += 3;// make space for the next position coords
            if (normal_index == normal_count) {
                // TOLOG: counting error maybe
                std::cerr << "Too many normals in file: " << filePath << "\n";
                return;
            }
        }
        else if (prefix == "vt"){}// ignored for now
        else if (prefix == "f"){
            std::string v1, v2, v3;
            stream >> v1 >> v2 >> v3;
            for (auto* v : {&v1, &v2, &v3}){
                if (true){// it is in the map
                    indices[indices_count++] = vertex_map[*v];
                }
                else{// it is not in the map
                    //TODO: we analyze v, make a vertex, assign the index of that vertex to the map with key 'v';
                    std::replace(v->begin(), v->end(), '/', ' ');
                    stream.clear();
                    stream.str(*v);
                    {// making a vertex
                    int i;
                    // positions
                    stream >> i;// index of the pos to use
                    i *= 3;// to the real index
                    vertices[vertex_index]     = positions[i++];// x
                    vertices[vertex_index + 1] = positions[i++];// y
                    vertices[vertex_index + 2] = positions[i];// z
                    // normals
                    stream >> i;// index of the normal to use
                    i *= 3;// to the real index
                    vertices[vertex_index + 3] = normals[i++];// x
                    vertices[vertex_index + 4] = normals[i++];// y
                    vertices[vertex_index + 5] = normals[i];// z
                    // // textures
                    // stream >> i;
                    // i *= 3;
                    // vertices[vertex_index + 6] = textures[i++];// x
                    // vertices[vertex_index + 7] = textures[i++];// y
                    // vertices[vertex_index + 8] = textures[i];// z

                    }
                    indices[indices_count++] = vertex_index / count_per_vertex;// two divisions better that 6/9 multiplications? better to access one one from indicies or the other way around?
                    vertex_map[*v] = vertex_index / count_per_vertex;
                    vertex_index += count_per_vertex;
                }
            }
        }
    }

    new(Mesh::meshFreelist.GetMem()) Mesh(name, vertices, indices, vertex_index, indices_count);
}
std::string LoadShader(const char* shaderPath){
    std::ifstream file(shaderPath);
    if (file.is_open()){

    }
    std::stringstream buffer;
    buffer << file.rdbuf();
    file.close();
    return buffer.str();
};
