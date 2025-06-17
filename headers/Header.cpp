#include <iostream>
#include "header.h"

Sam::Sam(int v) : value(v) {}
void Sam::print() {
    std::cout << "Value: " << value << std::endl;
}
