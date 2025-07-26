#include <iostream>
#include <sstream>
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <fstream>
#include <iostream>
#include <sstream>
#include <algorithm>
#include  <memory.h>
void Count(const char* path, int& vertexCount, int& texcoordCount, int& normalCount, int& faceCount){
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
    std::cout << vertexCount << std::endl;
}
void Load(const char* objPath){
    int vertexCount, texcoordCount, normalCount, faceCount;
    Count(objPath, vertexCount, texcoordCount, normalCount, faceCount);
    float pos[vertexCount], normal[normalCount], tex[texcoordCount];
    int indices[faceCount * 3];
    int v, n, t, i;
    std::ifstream file(objPath, std::ios::in);
    if (!file.is_open()) {
        std::cerr << "Failed to open file: " << objPath << "\n";
    }
    std::string line;
    while (std::getline(file, line)){
        std::istringstream ss(line);
        std::string prefix;
        ss >> prefix;
        if (prefix == "v") {
            ss >> pos[v++] >> pos[v++] >> pos[v++];
        } else if (prefix == "vt") {
            ss >> tex[t++] >> tex[t++] >> tex[t++];
        } else if (prefix == "vn") {
            ss >> normal[n++] >> normal[n++] >> normal[n++];
        }else if (prefix == "f") {
            std::string vert;
            for (int j = 0; j < 4; ++j) {
                ss >> vert;
                std::replace(vert.begin(), vert.end(), '/', ' ');
                std::istringstream vss(vert);
                vss >> indices[i++] >> indices[i++] >> indices[i++];
            }
        }
    }
    file.close();
    std::cout << "face count: " << faceCount << ", " << indices[faceCount * 3 - 1] << std::endl;
}

int main(){
    int v, t, n, i;
    // Count("/home/saros/Cpp/Model/10716_JetFighter_v2.obj", v, t, n, i);
    // std::cout << v << ", " << t << ", " << n << ", "<< i << std::endl;
    // std::cout << (v + t + n + i) << std::endl;
    Load("/home/saros/Cpp/Model/10716_JetFighter_v2.obj");
    return 0;
};