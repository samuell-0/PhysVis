#include <iostream>
#include <fstream>
#include <string>
#include "Utility/rapidjson/document.h"
#include <iostream>
#include "rapidjson/document.h"

void Mesh(const char* path){
    std::ifstream file(path, std::ios::in);
    file.seekg(0, std::ios::end);
    size_t size = file.tellg();
    file.seekg(0);
    char* data = new char[size];
    file.read(data, size);
    char magic[5];
    for (int i = 0; i < 4; i++) magic[i] = data[i];
    uint32_t version = *(uint32_t*)(data + 4);
    uint32_t totalLength = *(uint32_t*)(data + 8);

    uint32_t jsonLength = *(uint32_t*)(data + 12);
    uint32_t jsonType = *(uint32_t*)(data + 16);
    char* jsonStart = data + 20;

    char* binHeader = data + 20 + jsonLength;
    uint32_t binLength = *(uint32_t*)(binHeader);
    uint32_t binType   = *(uint32_t*)(binHeader + 4);
    char* binData      = binHeader + 8;

    rapidjson::Document doc;
    doc.Parse(jsonStart, jsonLength);
    if (doc.HasParseError()) {
        std::cerr << "JSON parse error\n";
        return;
    }
    const auto& mesh = doc["meshes"][0];  // Take the first mesh
    const auto& primitive = mesh["primitives"][0];  // First primitive

    int posAccessorIndex = primitive["attributes"]["POSITION"].GetInt();
    int normalAccessorIndex = primitive["attributes"]["NORMAL"].GetInt();
    int idxAccessorIndex = primitive["indices"].GetInt();


    const auto& accessors = doc["accessors"];
    const auto& bufferViews = doc["bufferViews"];

    //NORMAL
    const auto& normalAccessor = accessors[normalAccessorIndex];
    int normalBufferViewIndex = normalAccessor["bufferView"].GetInt();
    int normalCount = normalAccessor["count"].GetInt();
    int normalByteOffset = normalAccessor.HasMember("byteOffset") ? normalAccessor["byteOffset"].GetInt() : 0;

    const auto& normalView = bufferViews[normalBufferViewIndex];
    int normalViewOffset = normalView.HasMember("byteOffset") ? normalView["byteOffset"].GetInt() : 0;
    int normalStride = normalView.HasMember("byteStride") ? normalView["byteStride"].GetInt() : 12;  // assume vec3 float = 3*4

    const float* normals = reinterpret_cast<const float*>(binData + normalViewOffset + normalByteOffset);

    // POSITION
    const auto& posAccessor = accessors[posAccessorIndex];
    int posBufferViewIndex = posAccessor["bufferView"].GetInt();
    int posCount = posAccessor["count"].GetInt();
    int posByteOffset = posAccessor.HasMember("byteOffset") ? posAccessor["byteOffset"].GetInt() : 0;

    const auto& posView = bufferViews[posBufferViewIndex];
    int posViewOffset = posView.HasMember("byteOffset") ? posView["byteOffset"].GetInt() : 0;
    int posStride = posView.HasMember("byteStride") ? posView["byteStride"].GetInt() : 12;  // assume vec3 float = 3*4

    const float* positions = reinterpret_cast<const float*>(binData + posViewOffset + posByteOffset);

    // INDICES
    const auto& idxAccessor = accessors[idxAccessorIndex];
    int idxBufferViewIndex = idxAccessor["bufferView"].GetInt();
    int idxCount = idxAccessor["count"].GetInt();
    int idxByteOffset = idxAccessor.HasMember("byteOffset") ? idxAccessor["byteOffset"].GetInt() : 0;

    const auto& idxView = bufferViews[idxBufferViewIndex];
    int idxViewOffset = idxView.HasMember("byteOffset") ? idxView["byteOffset"].GetInt() : 0;

    // Most .glb indices are unsigned shorts (uint16_t), but check "componentType"
    int idxComponentType = idxAccessor["componentType"].GetInt();
    const void* indicesRaw = binData + idxViewOffset + idxByteOffset;

    // You may need to cast based on componentType
    if (idxComponentType == 5123) { // UNSIGNED_SHORT
        const uint16_t* indices = reinterpret_cast<const uint16_t*>(indicesRaw);
        // Use indices[i]...
    } else if (idxComponentType == 5125) { // UNSIGNED_INT
        const uint32_t* indices = reinterpret_cast<const uint32_t*>(indicesRaw);
        // Use indices[i]...
    }
}
int main(){
    Mesh("/home/saros/Cpp/Model/Wolf-Blender-2.82a.glb");
    return 0;
}