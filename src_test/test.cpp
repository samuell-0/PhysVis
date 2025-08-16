#include "Utility/utility.h"
#include <iostream>
int main(){
    int* arr[10] = {nullptr};
    arr[1] = nullptr;
    CompactArray(arr, 10);
    for (int i = 0; i < 10; ++i)
        std::cout << i << ", " << arr[i] << std::endl;
    return 0;
}