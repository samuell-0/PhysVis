#include <iostream>
#include <sstream>
#include <string>
#include <iostream>
int main(){
    std::string line = "v 1.0 2.0 3.0";
    std::istringstream ss(line);

    std::string type;
    float x, y, z;
    ss >> type >> x >> y >> z;

    std::cout << type << ": " << x << ", " << y << ", " << z << "\n";
    return 1;
}