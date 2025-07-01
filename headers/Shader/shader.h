#pragma once
#include <string>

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

        void use() const;

        void setFloatV3(const char* name, float v1, float v2, float v3);

        void check_success();

        void setint(const char* text, int value);
};