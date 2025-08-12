#include <fstream>
#include <iostream>

class Base {
public:
    void virtual foo() = 0;
};

class Derived : public Base {
public:
    void foo() { std::cout << "Derived foo\n"; }
};

int main(){
    Base* ptr = new Derived();
    ptr->foo();
    return 1;
}