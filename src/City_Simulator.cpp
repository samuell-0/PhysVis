// "
// struct OBJCounts {
//     int vertexCount = 0;
//     int texcoordCount = 0;
//     int normalCount = 0;
//     int faceCount = 0;
// };

// OBJCounts CountOBJ(const char* filename) {
//     OBJCounts counts;

//     FILE* file = fopen(filename, "r");
//     if (!file) return counts;  // Could handle error better

//     char line[256];
//     while (fgets(line, sizeof(line), file)) {
//         if (line[0] == 'v' && line[1] == ' ') {
//             counts.vertexCount++;
//         } else if (line[0] == 'v' && line[1] == 't') {
//             counts.texcoordCount++;
//         } else if (line[0] == 'v' && line[1] == 'n') {
//             counts.normalCount++;
//         } else if (line[0] == 'f' && line[1] == ' ') {
//             counts.faceCount++;
//         }
//         // ignore other lines (comments, etc)
//     }

//     fclose(file);
//     return counts;
// }

// #include <iostream>
// #include <fstream>
// #include <sstream>
// #include <vector>
// #include <string>

// bool LoadOBJ(const std::string& path,
//              std::vector<Vec3>& out_vertices,
//              std::vector<Vec2>& out_texcoords,
//              std::vector<Vec3>& out_normals,
//              std::vector<Face>& out_faces)
// {
//     std::ifstream file(path);
//     if (!file.is_open()) {
//         std::cerr << "Failed to open file: " << path << "\n";
//         return false;
//     }

//     std::vector<Vec3> temp_vertices;
//     std::vector<Vec2> temp_texcoords;
//     std::vector<Vec3> temp_normals;

//     std::string line;
//     while (std::getline(file, line)) {
//         std::istringstream ss(line);
//         std::string prefix;
//         ss >> prefix;

//         if (prefix == "v") {
//             Vec3 v;
//             ss >> v.x >> v.y >> v.z;
//             temp_vertices.push_back(v);
//         } else if (prefix == "vt") {
//             Vec2 vt;
//             ss >> vt.u >> vt.v;
//             temp_texcoords.push_back(vt);
//         } else if (prefix == "vn") {
//             Vec3 vn;
//             ss >> vn.x >> vn.y >> vn.z;
//             temp_normals.push_back(vn);
//         } else if (prefix == "f") {
//             Face face;
//             std::string vert;
//             for (int i = 0; i < 3; ++i) {
//                 ss >> vert;
//                 std::replace(vert.begin(), vert.end(), '/', ' ');  // Replace / with space
//                 std::istringstream vss(vert);
//                 vss >> face.vIdx[i] >> face.tIdx[i] >> face.nIdx[i];

//                 // Convert to 0-based index
//                 face.vIdx[i]--;
//                 face.tIdx[i]--;
//                 face.nIdx[i]--;
//             }
//             out_faces.push_back(face);
//         }
//     }

//     out_vertices = std::move(temp_vertices);
//     out_texcoords = std::move(temp_texcoords);
//     out_normals = std::move(temp_normals);

//     return true;
// }
// "
int main(){
    return 1;
}