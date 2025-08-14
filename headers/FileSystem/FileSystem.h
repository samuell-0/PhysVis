#pragma once
#include <sstream>
#include <iostream>
#include <fstream>
#include <algorithm>
#include <glad/glad.h>
#include "Mesh/Mesh.h"
#include "External/rapidjson/document.h"
#include "SceneNode/SceneNode.h"
#include <unordered_map>


struct VertexKey{
    int v, vn;
    bool operator==(const VertexKey& other) const {
        return v == other.v && vn == other.vn;
    }
};
void _LoadOBJ(float* _pos, float* _normal, VertexKey* _indices, const char* path);
void _Count(const char* path, int& _posCount, int& _normalCount, int& _faceCount);
Mesh* LoadOBJ(const char* path);
Mesh* LoadGLB(const char* path);

namespace std {
    template <>
    struct hash<VertexKey> {
        std::size_t operator()(const VertexKey& k) const {
            return (std::hash<int>()(k.v)) ^ (std::hash<int>()(k.vn) << 1);
        }
    };
}