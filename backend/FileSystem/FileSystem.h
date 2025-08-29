#include <string>

struct V3 {
    float x, y, z;
    
};
// Must be triangulated
void LoadMesh_obj(const char* name, const char* filePath);
std::string LoadShader(const char* shaderPath);
