#include "FileSystem.h"
#include <sstream>
#include <iostream>
#include <fstream>
#include <algorithm>
#include <unordered_map>
#include "Window/Window.h"
#include <string>
void count(std::ifstream& file, unsigned int& pos_count, unsigned int& normal_count, unsigned int& uv_count, unsigned int& face_count){
    std::string line;
    std::string prefix;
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
    file.clear();
    file.seekg(0, std::ios::beg);
}
Mesh* LoadMesh_obj(const char* name, const char* filePath) {
    unsigned int pos_count    = 0;
    unsigned int face_count   = 0;
    unsigned int normal_count = 0;
    unsigned int uv_count     = 0;
    // {
    //     std::string name_str = name;
    //     u_int8_t pos = name_str.find_last_of('.');
    //     std::string exe = name_str.substr(pos + 1);
    //     if (exe != "obj")
    //         // TOLOG
    //         std::cerr << "wrong file type (.obj expected): " << filePath << "\n";
    // }
    std::ifstream file(filePath, std::ios::in);
    if (!file.is_open()) {
        logCallBack("Failed to open file: ", logMassage);
        return nullptr;
    }
    count(file, pos_count, normal_count, uv_count, face_count);
    float* positions = new float[pos_count * 3];
    float* normals   = new float[normal_count * 3];
    // textures = new float[uv_count * 3];// ignored for now

    int count_per_vertex = 6;
    if (normal_count == 0) count_per_vertex = 3;
    float* vertices = new float[(face_count * 3) * count_per_vertex];// worst case; (vertex count) * data per vertex(pos and nomal only for now)
    unsigned int* indices = new unsigned int[face_count * 3];// worst case; each face is a triangle    
    std::unordered_map<std::string, unsigned int> vertex_map;

    unsigned int pos_index     = 0;
    unsigned int normal_index  = 0;
    unsigned int tex_index     = 0;
    unsigned int indices_count = 0;
    unsigned int vertex_index  = 0;

    std::string line;
    std::string prefix;
    std::istringstream stream(line);
    while (std::getline(file, line)){
        stream.clear();
        stream.str(line);
        stream >> prefix;

        if (prefix == "v"){
            stream >> positions[pos_index++] >> positions[pos_index++] >> positions[pos_index++];
            // for (int i = 1; i < 4; ++i)
            //     if (positions[pos_index - i] < -50){
            //         std::cout << (pos_index - i) << " lol : " << positions[pos_index - i] << std::endl;
            //     }
            if (pos_index > pos_count * 3) {
                // TOLOG: counting error maybe
                std::cerr << "Too many vertices in file: " << filePath << "\n";
                return nullptr;
            }
        }
        else if (prefix == "vn"){
            stream >> normals[normal_index++] >> normals[normal_index++] >> normals[normal_index++];
            if (normal_index > normal_count * 3) {// > because we increment even if we are don: .^.
                // TOLOG: counting error maybe
                std::cerr << "Too many normals in file: " << filePath << "\n";
                return nullptr;
            }
        }
        else if (prefix == "vt"){}// ignored for now
        else if (prefix == "f"){
            std::string v1, v2, v3;
            stream >> v1 >> v2 >> v3;
            for (std::string* v : {&v1, &v2, &v3}){
                if (vertex_map.find(*v) != vertex_map.end()){// it is in the map
                    indices[indices_count++] = vertex_map[*v];
                    std::cout << "herej" << std::endl;
                }
                else{// it is not in the map
                    //TODO: we analyze v, make a vertex, assign the index of that vertex to the map with key 'v';
                    std::replace(v->begin(), v->end(), '/', ' ');
                    std::replace(v->begin(), v->end(), '/', ' ');// coz some have / twice
                    stream.clear();
                    stream.str(*v);
                    {// making a vertex
                    int i;
                    // positions
                    stream >> i;// index of the pos to use
                    i = (i - 1) * 3;// to the real index
                    vertices[vertex_index]     = positions[i++];// x
                    vertices[vertex_index + 1] = positions[i++];// y
                    vertices[vertex_index + 2] = positions[i];// z
                    // textures
                    stream >> i;
                    // i = (i - 1) * 3;
                    // vertices[vertex_index + 6] = textures[i++];// x
                    // vertices[vertex_index + 7] = textures[i++];// y
                    // vertices[vertex_index + 8] = textures[i];// z
                    // normals
                    stream >> i;// index of the normal to use
                    i = (i - 1) * 3;// to the real index
                    vertices[vertex_index + 3] = normals[i++];// x
                    vertices[vertex_index + 4] = normals[i++];// y
                    vertices[vertex_index + 5] = normals[i];// z

                    }
                    indices[indices_count++] = vertex_index / count_per_vertex;// two divisions better that 6/9 multiplications? better to access one one from indicies or the other way around?
                    vertex_map[*v] = vertex_index / count_per_vertex;
                    vertex_index += count_per_vertex;
                }
            }
        }
    }
    Mesh* mesh = new(Mesh::meshFreelist.GetMem()) Mesh(name, vertices, indices, vertex_index, indices_count, count_per_vertex);
    // delete[] textures;
    delete[] positions;
    delete[] normals;
    delete[] vertices;
    delete[] indices;
    return mesh;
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
