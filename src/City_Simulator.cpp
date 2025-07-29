#include <iostream>
#include <fstream>
#include <string>
#include "Utility/rapidjson/document.h"
#include <iostream>
#include "rapidjson/document.h"

void parseGLTFJson(const char* jsonStart, size_t jsonLength) {
    rapidjson::Document doc;
    // Parse JSON in-situ if you want to modify the buffer (optional)
    // or copy it into doc:
    doc.Parse(jsonStart, jsonLength);

    if (doc.HasParseError()) {
        std::cerr << "JSON parse error\n";
        return;
    }

    // Access meshes -> primitives -> attributes -> POSITION
    const auto& meshes = doc["meshes"];
    int posAccessorIndex = meshes[0]["primitives"][0]["attributes"]["POSITION"].GetInt();

    std::cout << "POSITION accessor index: " << posAccessorIndex << std::endl;
}

int main(){
    std::ifstream file("/home/saros/Cpp/Model/Wolf-Blender-2.82a.glb");
    file.seekg(0, std::ios::end);
    std::size_t size = file.tellg();
    file.seekg(0, std::ios::beg);
    char* data = new char[size];
    file.read(data, size);
    char magic[5];
    for (int i = 0; i < 4; ++i) {
        magic[i] = *(char*)(data + i);
    }
    magic[4] = '\0';
    uint32_t version = *(uint32_t*)(data + 4);
    uint32_t totalLength = *(uint32_t*)(data + 8);

    uint32_t jsonLength = *(uint32_t*)(data + 12);
    uint32_t jsonType = *(uint32_t*)(data + 16);
    char* jsonStart = data + 20;

    char* binHeader = data + 20 + jsonLength;
    uint32_t binLength = *(uint32_t*)(binHeader);
    uint32_t binType   = *(uint32_t*)(binHeader + 4);
    char* binData      = binHeader + 8; // This is the binary buffer!

    parseGLTFJson(jsonStart, jsonLength);

    delete[] data;
    file.close();
    return 0;
}