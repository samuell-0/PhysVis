#include <thread>
#include <semaphore>
#include <iostream>
#include <Utility/utility.h>
struct data{
    int value;
};
std::binary_semaphore signal_to_update{0};
std::binary_semaphore signal_to_render{1};
void sam(){
    std::this_thread::sleep_for(std::chrono::milliseconds(10000));
    signal_to_update.release();
}

int main(int argc, char* argv[]) {
    // int i = 0;
    // std::thread t(sam);
    // while (true) {
    //     std::cout << i++ << std::endl;
    //     signal_to_update.acquire();
    // }
    // t.join();
    data i = {0};
    data j = {1};
    data* I = &i;
    data* J = &j;
    std::cout << (*I).value << std::endl;
    std::cout << (*J).value << std::endl;
    std::swap(I, J);
    std::cout << (*I).value << std::endl;
    std::cout << (*J).value << std::endl;
    return 0;
}