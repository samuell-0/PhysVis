#include "Shader.h"
#include <glad/glad.h>
#include <string>
#include "FileSystem/FileSystem.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "Mesh/Mesh.h"
#include <sys/inotify.h>
#include <sys/eventfd.h>

int inotifyFileDescriptor = inotify_init();
std::atomic<bool> shader_read_signal(false);
// Shader* Shader::shaders[MAX_SHADER_COUNT] = {nullptr};
FreeList Shader::shaderFreelist(sizeof(Shader), MAX_SHADER_COUNT);
uint8_t Shader::inUse = 0;
uint8_t Shader::shaderCount = 0;
bool Shader::autoReload = false;

Shader::Shader(const char* _label, const char* vertexPath, const char* fragmentPath):shaderIndex(shaderCount), vertexPath(vertexPath), fragmentPath(fragmentPath) {
    strncpy(label, _label, sizeof(label)-1);
    label[sizeof(label)-1] = '\0';
    unsigned int vertexshader = glCreateShader(GL_VERTEX_SHADER);
    unsigned int fragmentshader = glCreateShader(GL_FRAGMENT_SHADER);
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

    // for (int i = 0; i < MAX_LIGHT_COUNT; ++i){
    //     char posAdr[32];
    //     char colorAdr[32];
    //     char constantAdr[32];
    //     char linearAdr[32];
    //     char quadraticAdr[32];
    //     snprintf(posAdr, sizeof(posAdr), "lights[%d].lightPos", i);
    //     snprintf(colorAdr, sizeof(colorAdr), "lights[%d].lightColor", i);
    //     snprintf(constantAdr, sizeof(constantAdr), "lights[%d].lightConstant", i);
    //     snprintf(linearAdr, sizeof(linearAdr), "lights[%d].lightLinear", i);
    //     snprintf(quadraticAdr, sizeof(quadraticAdr), "lights[%d].lightQuadratic", i);
    //     LightPosLocs[i] = glGetUniformLocation(program, posAdr);
    //     LightColorLocs[i] = glGetUniformLocation(program, colorAdr);
    //     LightConstantLocs[i] = glGetUniformLocation(program, constantAdr);
    //     LightLinearLocs[i] = glGetUniformLocation(program, linearAdr);
    //     LightQuadraticLocs[i] = glGetUniformLocation(program, quadraticAdr);
    // }

    Use(shaderCount++);
    // shaderCount ++;
}
Shader::~Shader() {
    glDeleteProgram(program);
    shaderFreelist.Free(this);
};
bool compileShader(unsigned int shader, const char* shaderCode) {
    glShaderSource(shader, 1, &shaderCode, NULL);
    glCompileShader(shader);
    int success;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        char infoLog[512];
        glGetShaderInfoLog(shader, 512, NULL, infoLog);
        std::cerr << "Shader compilation failed: " << infoLog << std::endl;
        return false;
    }
    return true;
}
bool linkProgram(unsigned int program, unsigned int vertexShader, unsigned int fragmentShader) {
    glAttachShader(program, vertexShader);
    glAttachShader(program, fragmentShader);
    glLinkProgram(program);
    int success;
    glGetProgramiv(program, GL_LINK_STATUS, &success);
    if (!success) {
        char infoLog[512];
        glGetProgramInfoLog(program, 512, NULL, infoLog);
        std::cerr << "Program linking failed: " << infoLog << std::endl;
        return false;
    }
    return true;
}
// void Shader::Reload(){
//     char buf[100];
//     read(inotifyFileDescriptor, *void, 100);
//     shaders[inUse]->reload();
// }

// This function is not thread safe; should be called from the main thread only
// NOTE: make me better/efficient
void Shader::Reload() {// FIXME: minimize string usage
    unsigned int vertexshader;
    std::string vertexCode = LoadShader(vertexPath);
    const char* vShaderCode = vertexCode.c_str();
    if (!compileShader(vertexshader, vShaderCode)) {
        std::cerr << "Failed to compile vertex shader." << std::endl;
        return;
    }

    unsigned int fragmentshader;
    std::string fragmentCode = LoadShader(fragmentPath);
    const char* fShaderCode = fragmentCode.c_str();
    if (!compileShader(fragmentshader, fShaderCode)) {
        std::cerr << "Failed to compile fragment shader." << std::endl;
        return;
    }
    unsigned int newProgram = glCreateProgram();
    // Re-link the program
    if (linkProgram(newProgram, vertexshader, fragmentshader)) {
        // If linking was successful, delete the old program and update the program variable
        glDeleteProgram(program);
        program = newProgram;
        glUseProgram(program);
        std::cout << "Shader reloaded successfully." << std::endl;
    } else {
        glDeleteProgram(newProgram);
        std::cerr << "Failed to link shader program after reload." << std::endl;
    }
    glDeleteShader(vertexshader);
    glDeleteShader(fragmentshader);
    this->_use();
}
void Shader::Delete(){
    glDeleteProgram(program);
    shaderFreelist.Free(this);
}
void Shader::_use() const{
    if (program == 0) {
        logCallBack(">Shader program is not initialized.\n");
        return;
    }
    glUseProgram(program);

}
void Shader::Use(int shaderIndex){
    if (shaderIndex < 0 || shaderIndex >= MAX_SHADER_COUNT || ((Shader*)shaderFreelist[shaderIndex]) == nullptr) {
        std::cerr << "Shader shaderIndex out of bounds or shader not initialized." << std::endl;
        return;
    }
    // NOTE: Here I have to delete any previous watch and add this shader's paths to the watch
    // inotify_rm_watch(inotifyFileDescriptor, 0);// 0 assuming there is only going to be one watch added
    // inotify_add_watch(inotifyFileDescriptor, ((Shader*)shaderFreelist[shaderIndex])->vertexPath, IN_MODIFY);
    inotify_add_watch(inotifyFileDescriptor, ((Shader*)shaderFreelist[shaderIndex])->fragmentPath, IN_CLOSE_WRITE);
    ((Shader*)shaderFreelist[shaderIndex])->_use();
    inUse = shaderIndex;
}


void Shader::setfloatv3(const char* label_, float v0, float v1, float v2) const {
        glUniform3f(glGetUniformLocation(program, label_), v0, v1, v2);
};
void Shader::setfloatv4(const char* label_, float v0, float v1, float v2, float v3) const {
    glUniform4f(glGetUniformLocation(program, label_), v0, v1, v2, v3);
};
void Shader::setfloatv3(const char* label_, glm::vec3 vec3) const {
        glUniform3f(glGetUniformLocation(program, label_), vec3.x, vec3.y, vec3.z);
};
void Shader::setfloatv4(const char* label_, glm::vec4 vec4) const {
    glUniform4f(glGetUniformLocation(program, label_), vec4.x, vec4.y, vec4.z, vec4.w);
};
void Shader::setmat3(const char* label_, glm::mat3 mat3) const {
    glUniformMatrix3fv(glGetUniformLocation(program, label_), 1, GL_FALSE, glm::value_ptr(mat3));
};

void Shader::setmat4(const char* label_, glm::mat4 mat4) const {
    glUniformMatrix4fv(glGetUniformLocation(program, label_), 1, GL_FALSE, glm::value_ptr(mat4));
};

void Shader::setfloat(const char* label_, float value) const {
    glUniform1f(glGetUniformLocation(program, label_), value);
}
void Shader::setint(const char* label_, int value) const {
    glUniform1i(glGetUniformLocation(program, label_), value);
}
