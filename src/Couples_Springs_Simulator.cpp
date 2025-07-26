#include <iostream>
void _Count(const char* path, int& vertexCount, int& texcoordCount, int& normalCount, int& faceCount){
    FILE* file = fopen(path, "r");
    if (!file){
        std::cerr << "failed to open mesh file" << std::endl;
        return;
    }
    char line[256]; //a guess of what one line should not exceed!
    while(fgets(line, sizeof(line), file)){
        std::cout << line << std::endl;
        if   (line[0] == 'v' && line[1] == ' ' )   vertexCount++;
        else if(line[0] == 'v' && line[1] == 't' ) texcoordCount++;
        else if(line[0] == 'v' && line[1] == 'n' ) normalCount++;
        else if(line[0] == 'f' && line[1] == ' ' ) faceCount++;
        }
    fclose(file);
}
int main(){
    int v, vt, vn, f;
    _Count("/home/saros/Cpp/sam.obj", v, vt, vn, f);
    std::cout << v << " " << vt << " " << vn << " " << " " << f << std::endl;
    return 1;
}