#pragma once
#include <string>
#include <glm/glm.hpp>
#include <atomic>
#include "Utility/utility.h"
#define MAX_SHADER_COUNT 5
#define MAX_LIGHT_COUNT 4
extern int inotifyFileDescriptor;
extern std::atomic<bool> shader_read_signal;
//should always be created by new
class Mesh;

class Shader
{
    private:
        unsigned int vertexshader;
        unsigned int fragmentshader;

        const char* ShaderCode;
        char InfoLog[512];
        int success;

        void _use() const;
    public:
        unsigned int program;
        unsigned int LightPosLocs[MAX_LIGHT_COUNT];
        unsigned int LightColorLocs[MAX_LIGHT_COUNT];
        unsigned int LightConstantLocs[MAX_LIGHT_COUNT];
        unsigned int LightLinearLocs[MAX_LIGHT_COUNT];
        unsigned int LightQuadraticLocs[MAX_LIGHT_COUNT];
        unsigned int LightCountLoc;
        // static Shader* shaders[MAX_SHADER_COUNT];
        static FreeList shaderFreelist;
        static int shaderCount;
        static int inUse;
        static bool autoReload;
        int shaderIndex;
        const char* label;
        int watchDescriptor;
        Shader(const char* _label, const char* vertexPath, const char* fragmentPath);
        ~Shader();
        const char* vertexPath;
        const char* fragmentPath;
        static void Use(int shaderIndex = 0); // NOTE: I made this defult argument in thought we should always have a simple shader initialized at the start of the program
        void setfloatv3(const char* name, float v0, float v1, float v2) const;
        void setfloatv4(const char* name, float v0, float v1, float v2, float v3) const;
        void setfloatv3(const char* name, glm::vec3 vec3) const;
        void setfloatv4(const char* name, glm::vec4 vec4) const;
        void setmat3(const char* name, glm::mat3 mat3) const;
        void setmat4(const char* name, glm::mat4 mat4) const;
        void setfloat(const char* name, float value) const;
        void setint(const char* name, int value) const;
        void Reload();
        void Delete();
        // void setLightCount(int count) const {
        //     glUniform1i(LightCountLoc, count);
        // }
};