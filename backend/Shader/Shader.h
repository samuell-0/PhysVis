#pragma once
#include <string>
#include <glm/glm.hpp>
#include <atomic>
#include "Utility/utility.h"
#include <cstdint>
#define MAX_SHADER_COUNT 5
#define MAX_LIGHT_COUNT 4
extern int inotifyFileDescriptor;
extern std::atomic<bool> shader_read_signal;
//should always be created by new
class Mesh;

class Shader
{
    private:
        char InfoLog[512];
        const char* ShaderCode;

        void _use() const;
    public:
        // NOTE: meh, I don't really have to control lights from the the ui do i?
        // unsigned int LightPosLocs[MAX_LIGHT_COUNT];
        // unsigned int LightColorLocs[MAX_LIGHT_COUNT];
        // unsigned int LightConstantLocs[MAX_LIGHT_COUNT];
        // unsigned int LightLinearLocs[MAX_LIGHT_COUNT];
        // unsigned int LightQuadraticLocs[MAX_LIGHT_COUNT];
        // unsigned int LightCountLoc;
        const char* vertexPath;
        const char* fragmentPath;
        char label[64];
        unsigned int program;
        int watchDescriptor;
        uint8_t shaderIndex;

        static FreeList shaderFreelist;
        static uint8_t shaderCount;
        static uint8_t inUse;
        static bool autoReload;
        static void Use(int shaderIndex = 0); // NOTE: I made this defult argument in thought we should always have a simple shader initialized at the start of the program
        
        Shader(const char* _label, const char* vertexPath, const char* fragmentPath);
        ~Shader();
        void setfloatv3(const char* label_, float v0, float v1, float v2) const;
        void setfloatv4(const char* label_, float v0, float v1, float v2, float v3) const;
        void setfloatv3(const char* label_, glm::vec3 vec3) const;
        void setfloatv4(const char* label_, glm::vec4 vec4) const;
        void setmat3(const char* label_, glm::mat3 mat3) const;
        void setmat4(const char* label_, glm::mat4 mat4) const;
        void setfloat(const char* label_, float value) const;
        void setint(const char* label_, int value) const;
        void Reload();
        void Delete();
        // void setLightCount(int count) const {
        //     glUniform1i(LightCountLoc, count);
        // }
};