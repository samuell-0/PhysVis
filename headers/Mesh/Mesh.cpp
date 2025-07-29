#include "Mesh.h"

Mesh::~Mesh() {
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);
    glDeleteVertexArrays(1, &VAO);
}
Mesh::Mesh(const float* vertices, const int* indices, int count_of_each_virtex_, int count_vertices, int count_triangles):
index(0), place(0), count_triangles(count_triangles), count_vertices(count_vertices)
{
    stride = count_of_each_virtex_ * sizeof(float);

    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, stride*count_vertices, vertices, GL_STATIC_DRAW);

    if (indices != nullptr && count_triangles > 0) {
        glGenBuffers(1, &EBO);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(int) * count_triangles * 3, indices, GL_STATIC_DRAW);
    }

    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);
}
void Mesh::_LoadOBJ(float* _pos, float* norm, VertexKey* _vertexKeys, const char* path){
    int v = 0, n = 0, t = 0, i = 0;
    std::ifstream file(path, std::ios::in);
    if (!file.is_open()) {
        std::cerr << "Failed to open file: " << path << "\n";
    }
    std::string line;
    while (std::getline(file, line)){
        std::istringstream ss(line);
        std::string prefix;
        ss >> prefix;
        if (prefix == "v") {
            ss >> _pos[v++] >> _pos[v++] >> _pos[v++];
        } else if (prefix == "vn") {
            ss >> norm[n++] >> norm[n++] >> norm[n++];
        }else if (prefix == "f") {
            std::string vert;
            VertexKey quadVerts[4];
            for (int j = 0; j < 4; ++j) {
                ss >> vert;
                std::replace(vert.begin(), vert.end(), '/', ' ');
                std::istringstream vss(vert);
                float skip;
                vss >> quadVerts[j].v >> skip >> quadVerts[j].vn;
            }

            _vertexKeys[i++] = quadVerts[0];
            _vertexKeys[i++] = quadVerts[1];
            _vertexKeys[i++] = quadVerts[2];

            _vertexKeys[i++] = quadVerts[0];
            _vertexKeys[i++] = quadVerts[2];
            _vertexKeys[i++] = quadVerts[3];

        }
    }
    file.close();
}
Mesh::Mesh(const char* path){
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

    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);
    glGenBuffers(1, &EBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    if (idxComponentType == 5123) { // UNSIGNED_SHORT
        std::cout << "Using UNSIGNED_SHORT indices\n";
        const uint16_t* indices = reinterpret_cast<const uint16_t*>(indicesRaw);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(uint16_t) * idxCount, indices, GL_STATIC_DRAW);
    } else if (idxComponentType == 5125) { // UNSIGNED_INT
        std::cout << "Using UNSIGNED_INT indices\n";
        const uint32_t* indices = reinterpret_cast<const uint32_t*>(indicesRaw);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(uint32_t) * idxCount, indices, GL_STATIC_DRAW);
    }

    GLuint posVBO, normVBO;
    glGenBuffers(1, &posVBO);
    glBindBuffer(GL_ARRAY_BUFFER, posVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(float) * posCount * 3, positions, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, (void*)0);
    glEnableVertexAttribArray(0);

    glGenBuffers(1, &normVBO);
    glBindBuffer(GL_ARRAY_BUFFER, normVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(float) * normalCount * 3, normals, GL_STATIC_DRAW);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 0, (void*)0);
    glEnableVertexAttribArray(1);

    count_indices = idxCount;

    delete[] data;
}
// Mesh::Mesh(const char* objPath){
//     int _posCount, _normalCount, faceCount;
//     _Count(objPath, _posCount, _normalCount, faceCount);
//     std::cout << "pos: " << _posCount << " face: " << faceCount * 6 << std::endl;
//     std::cout << "loss: " << (faceCount * 6 * 100) / (_posCount) << "%" << std::endl;
//     float* pos    = new float[_posCount * 3];
//     float* normal = new float[_normalCount * 3];

//     VertexKey* _Vertices = new VertexKey[faceCount * 6];
//     VertexKey* _Seen     = new VertexKey[faceCount * 4]; // We would've used_posCount if no two d/f vertices share the same Position
//     int*       indices   = new int[faceCount * 6];

//     int _seenCount = 0;

//     int _indexCount = 0;
    
//     float* _pos    = new float[_posCount * 3];// Using _posCount Because it is the number of unique vertices since not two vertices share one position
//     float* _normal = new float[_posCount * 3];// And sence we don't multiple vertices with the same position, we can use _posCount

//     _LoadOBJ(pos, normal, _Vertices, objPath);
//     std::unordered_map<VertexKey, int> _seen;
//     _seen.reserve(faceCount * 4);
//     for (int i = 0; i < faceCount * 6; ++i) {
//         VertexKey key = _Vertices[i];
//         if (auto it = _seen.find(key); it != _seen.end()) {
//             indices[_indexCount++] = it->second;
//         } else {
//             // New unique vertex
//             int v_idx  = key.v - 1;
//             int vn_idx = key.vn - 1;

//             _pos[_seenCount * 3 + 0] = pos[v_idx * 3 + 0];
//             _pos[_seenCount * 3 + 1] = pos[v_idx * 3 + 1];
//             _pos[_seenCount * 3 + 2] = pos[v_idx * 3 + 2];

//             _normal[_seenCount * 3 + 0] = normal[vn_idx * 3 + 0];
//             _normal[_seenCount * 3 + 1] = normal[vn_idx * 3 + 1];
//             _normal[_seenCount * 3 + 2] = normal[vn_idx * 3 + 2];

//             _seen[key]             = _seenCount;
//             indices[_indexCount++] = _seenCount++;
//         }
//     }
//     std::cout << "seen: " << _seenCount << std::endl;
//     delete[] pos;
//     delete[] normal;

//     delete[] _Vertices;
//     delete[] _Seen;

//     glGenVertexArrays(1, &VAO);
//     glBindVertexArray(VAO);

//     if (indices != nullptr) {
//         glGenBuffers(1, &EBO);
//         glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
//         glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(int) * _indexCount, indices, GL_STATIC_DRAW);
//     }

//     GLuint posVBO, normVBO;

//     glGenBuffers(1, &posVBO);
//     glBindBuffer(GL_ARRAY_BUFFER, posVBO);
//     glBufferData(GL_ARRAY_BUFFER, sizeof(float) * _posCount * 3, _pos, GL_STATIC_DRAW);
//     glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, (void*)0);
//     glEnableVertexAttribArray(0);

//     glGenBuffers(1, &normVBO);
//     glBindBuffer(GL_ARRAY_BUFFER, normVBO);
//     glBufferData(GL_ARRAY_BUFFER, sizeof(float) * _normalCount * 3, _normal, GL_STATIC_DRAW);
//     glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 0, (void*)0);
//     glEnableVertexAttribArray(1);

//     count_indices = _indexCount;
    
//     delete[] indices  ;

//     delete[] _pos;
//     delete[] _normal;
// }
Mesh** Mesh::meshs = new Mesh*[20];

void Mesh::_Count(const char* path, int& _posCount, int& _normalCount, int& _faceCount){

    _posCount = 0;
    _normalCount = 0;
    _faceCount = 0;

    FILE* file = fopen(path, "r");
    if (!file){
        std::cerr << "failed to open mesh file" << std::endl;
        return;
    }
    char line[256]; //a guess of what one line should not exceed!
    while(fgets(line, sizeof(line), file)){
        if   (line[0] == 'v' && line[1] == ' ' )   _posCount++;
        else if(line[0] == 'v' && line[1] == 'n' ) _normalCount++;
        else if(line[0] == 'f' && line[1] == ' ' ) _faceCount ++;
    }
    fclose(file);
}

void Mesh::ArrDraw()
{
    GLenum err;
    while ((err = glGetError()) != GL_NO_ERROR) std::cout << "GL error: " << err << std::endl;
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBindVertexArray(VAO);
    glDrawArrays(GL_TRIANGLES, 0, count_vertices);
}
void Mesh::ElemDraw()
{
    GLenum err;
    while ((err = glGetError()) != GL_NO_ERROR) std::cout << "GL error: " << err << std::endl;
    glBindVertexArray(VAO); // ✅ all attribute and index bindings are remembered here
    glDrawElements(GL_TRIANGLES, count_indices, GL_UNSIGNED_SHORT, nullptr);
}
void Mesh::Pointer(GLint size, GLenum type){
    glVertexAttribPointer(index, size, type, GL_FALSE, stride, (void*)(uintptr_t)place);
    glEnableVertexAttribArray(index);

    index++;
    this->place = this->place + size*sizeof(type);
}
void Mesh::AddMesh(int index){
    meshs[index] = this;
}
