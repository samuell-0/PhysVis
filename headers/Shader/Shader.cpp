#include "shader.h"
#include <glad/glad.h>
#include <string>
#include <fstream>
#include <sstream>
#include <iostream>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "../Object/Object.h"

Shader::Shader(const char* vertexPath, const char* fragmentPath){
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
}

void Shader::use(){
    glUseProgram(program);
    glDeleteShader(vertexshader);
    glDeleteShader(fragmentshader);
    Object::CurrShader = this;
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

void Shader::setfloatv3(const char* name, float v0, float v1, float v2){
        glUniform3f(glGetUniformLocation(program, name), v0, v1, v2);

};
void Shader::setfloatv4(const char* name, float v0, float v1, float v2, float v3){
    glUniform4f(glGetUniformLocation(program, name), v0, v1, v2, v3);
};

void Shader::setmat3(const char* name, glm::mat3 mat3){
    glUniformMatrix3fv(glGetUniformLocation(program, name), 1, GL_FALSE, glm::value_ptr(mat3));
};

void Shader::setmat4(const char* name, glm::mat4 mat4){
    this->use();
    glUniformMatrix4fv(glGetUniformLocation(program, name), 1, GL_FALSE, glm::value_ptr(mat4));
};

void Shader::setint(const char* name, int value){
    glUniform1i(glGetUniformLocation(program, name), value);
}
Shader* Shader::GetShader(){
    return this;
};
void Shader::check_success(){
    glGetShaderiv(fragmentshader, GL_COMPILE_STATUS, &success);
    if (!success){
        glGetShaderInfoLog(fragmentshader, 512, NULL, InfoLog);
        std::cout << "fragment complation failed: \n" << InfoLog << std::endl;
    }
    glGetShaderiv(vertexshader, GL_COMPILE_STATUS, &success);
    if (!success){
        glGetShaderInfoLog(vertexshader, 512, NULL, InfoLog);
        std::cout << "vertex complation failed: \n" << InfoLog << std::endl;
    }
    glGetProgramiv(program, GL_LINK_STATUS, &success);
    if (!success){
        glGetProgramInfoLog(program, 512, NULL, InfoLog);
        std::cout << "program linking failed: \n" << InfoLog << std::endl;
    }
}