#include "Shader.h"
#include <glad/glad.h>
#include <string>
#include <fstream>
#include <sstream>
#include <iostream>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "Mesh/Mesh.h"

Shader* Shader::shaders[MAX_SHADER_COUNT] = {nullptr};//{nullptr} sets all elements to nullptr
int Shader::inUse = 0;
int Shader::shaderCount = 0;

Shader::Shader(const char* _label, const char* vertexPath, const char* fragmentPath):shaderIndex(shaderCount), label(_label) {
    vertexshader = glCreateShader(GL_VERTEX_SHADER);
    fragmentshader = glCreateShader(GL_FRAGMENT_SHADER);

    std::string vertexCode = LoadShader(vertexPath);
    const char* vShaderCode = vertexCode.c_str();
    glShaderSource(vertexshader, 1, &vShaderCode, NULL);
    glCompileShader(vertexshader);

    std::string fragmentCode = LoadShader(fragmentPath);
    const char* fShaderCode = fragmentCode.c_str();
    glShaderSource(fragmentshader, 1, &fShaderCode, NULL);
    glCompileShader(fragmentshader);

    program = glCreateProgram();
    glAttachShader(program, vertexshader);
    glAttachShader(program, fragmentshader);
    glLinkProgram(program);
    
    glDeleteShader(vertexshader);
    glDeleteShader(fragmentshader);

    check_success();
    for (int i = 0; i < MAX_LIGHT_COUNT; ++i){
        char posAdr[32];
        char colorAdr[32];
        char constantAdr[32];
        char linearAdr[32];
        char quadraticAdr[32];
        snprintf(posAdr, sizeof(posAdr), "lights[%d].lightPos", i);
        snprintf(colorAdr, sizeof(colorAdr), "lights[%d].lightColor", i);
        snprintf(constantAdr, sizeof(constantAdr), "lights[%d].lightConstant", i);
        snprintf(linearAdr, sizeof(linearAdr), "lights[%d].lightLinear", i);
        snprintf(quadraticAdr, sizeof(quadraticAdr), "lights[%d].lightQuadratic", i);
        LightPosLocs[i] = glGetUniformLocation(program, posAdr);
        LightColorLocs[i] = glGetUniformLocation(program, colorAdr);
        LightConstantLocs[i] = glGetUniformLocation(program, constantAdr);
        LightLinearLocs[i] = glGetUniformLocation(program, linearAdr);
        LightQuadraticLocs[i] = glGetUniformLocation(program, quadraticAdr);
    }

    shaders[shaderCount] = this;
    shaderCount ++;
}
Shader::~Shader() {
    glDeleteProgram(program);
    glDeleteShader(vertexshader);
    glDeleteShader(fragmentshader);
};
void Shader::_use() const{
    if (program == 0) {
        std::cerr << "Shader program is not initialized." << std::endl;
        // return;
    }
    glUseProgram(program);

}
void Shader::Use(int shaderIndex){
    // if (shaderIndex < 0 || shaderIndex >= MAX_SHADER_COUNT || shaders[shaderIndex] == nullptr) {
    //     std::cerr << "Shader shaderIndex out of bounds or shader not initialized." << std::endl;
    //     return;
    // }
    // if (inUse == shaderIndex) return; // If the shader is already in use,
    shaders[shaderIndex]->_use();
    inUse = shaderIndex;
}

std::string Shader::LoadShader(const char* path){
    std::ifstream file(path);
    if (file.is_open()){

    }
    std::stringstream buffer;
    buffer << file.rdbuf();
    file.close();
    return buffer.str();
};

void Shader::setfloatv3(const char* name, float v0, float v1, float v2) const {
        glUniform3f(glGetUniformLocation(program, name), v0, v1, v2);
};
void Shader::setfloatv4(const char* name, float v0, float v1, float v2, float v3) const {
    glUniform4f(glGetUniformLocation(program, name), v0, v1, v2, v3);
};
void Shader::setfloatv3(const char* name, glm::vec3 vec3) const {
        glUniform3f(glGetUniformLocation(program, name), vec3.x, vec3.y, vec3.z);
};
void Shader::setfloatv4(const char* name, glm::vec4 vec4) const {
    glUniform4f(glGetUniformLocation(program, name), vec4.x, vec4.y, vec4.z, vec4.w);
};
void Shader::setmat3(const char* name, glm::mat3 mat3) const {
    glUniformMatrix3fv(glGetUniformLocation(program, name), 1, GL_FALSE, glm::value_ptr(mat3));
};

void Shader::setmat4(const char* name, glm::mat4 mat4) const {
    glUniformMatrix4fv(glGetUniformLocation(program, name), 1, GL_FALSE, glm::value_ptr(mat4));
};

void Shader::setfloat(const char* name, float value) const {
    glUniform1f(glGetUniformLocation(program, name), value);
}
void Shader::setint(const char* name, int value) const {
    glUniform1i(glGetUniformLocation(program, name), value);
}
void Shader::check_success(){
    glGetShaderiv(fragmentshader, GL_COMPILE_STATUS, &success);
    if (!success){
        glGetShaderInfoLog(fragmentshader, 512, NULL, InfoLog);
        std::cout << "\nfragment complation failed: \n" << InfoLog << std::endl;
    }
    glGetShaderiv(vertexshader, GL_COMPILE_STATUS, &success);
    if (!success){
        glGetShaderInfoLog(vertexshader, 512, NULL, InfoLog);
        std::cout << "\nvertex complation failed: \n" << InfoLog << std::endl;
    }
    glGetProgramiv(program, GL_LINK_STATUS, &success);
    if (!success){
        glGetProgramInfoLog(program, 512, NULL, InfoLog);
        std::cout << "\nprogram linking failed: \n" << InfoLog << std::endl;
    }
}
void Shader::Close(){
    for (int i = 0; i < MAX_SHADER_COUNT; ++i) 
        if (shaders[i]) {
            delete shaders[i];
            shaders[i] = nullptr;
        }
}