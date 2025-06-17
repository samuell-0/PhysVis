#include <iostream>
#include <string>
#include <sstream>
#include <fstream>

std::string LoadShader(const char* path){
    std::ifstream file(path);
    if (file.is_open()){

    }
    std::stringstream buffer;
    buffer << file.rdbuf();
    file.close();
    return buffer.str();
};

int main(){
    const char* shaderPath = "/home/saros/S/GLSL/shader_one/frag.glsl";
    std::cout << LoadShader(shaderPath) << std::endl;
    return 0;
}