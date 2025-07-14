#pragma once
#include <string>
#include <glm/glm.hpp>

class Object;

class Shader
{
    private:
        unsigned int vertexshader;
        unsigned int fragmentshader;
        unsigned int program;
        const char* ShaderCode;
        char InfoLog[512];
        int success;
    public:

        unsigned int ID;

        Shader(const char* vertexPath, const char* fragmentPath);

        std::string LoadShader(const char* path);

        void use();

        void setfloatv3(const char* name, float v0, float v1, float v2);
        
        void setfloatv4(const char* name, float v0, float v1, float v2, float v3);

        void setmat3(const char* name, glm::mat3 mat3);

        void setmat4(const char* name, glm::mat4 mat4);

        void setint(const char* name, int value);

        void check_success();

        Shader* GetShader();
};