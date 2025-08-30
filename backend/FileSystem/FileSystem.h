#include <string>
#include "Mesh/Mesh.h"
// Must be triangulated
Mesh* LoadMesh_obj(const char* name, const char* filePath);
std::string LoadShader(const char* shaderPath);
