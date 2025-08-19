#include <iostream>
#include <sys/inotify.h>
#include <unistd.h>
int main() {
    int fd = inotify_init();
    int wd = inotify_add_watch(fd, "/home/saros/Cpp/GLSL/Lighting/Lfrag.glsl", IN_MODIFY);
    char buf[100];
    while (true){
        int len = read(fd, buf, 100);
        if (len == -1){
            std::cout << "funk";
            return 0;
        }
        std::cout << "modified ass" << std::endl;
    }
}
