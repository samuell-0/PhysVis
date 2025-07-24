#include <fstream>
#include <iostream>

int main(){
    std::fstream s;
    s.open("/home/saros/Cpp/notes", std::ios::in);
    char data[100];
    s.getline(data, 200);
    std::cout << data << std::endl;
    return 1;
}