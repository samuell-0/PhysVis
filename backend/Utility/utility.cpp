#include "utility.h"
#include <iostream>
glm::vec3 uQuaternionToEuler(const glm::quat& q) {
    float sinr_cosp = 2.0f * (q.w * q.x + q.y * q.z);
    float cosr_cosp = 1.0f - 2.0f * (q.x * q.x + q.y * q.y);
    float roll = atan2(sinr_cosp, cosr_cosp);

    float sinp = 2.0f * (q.w * q.y - q.z * q.x);
    float pitch = fabs(sinp) >= 1.0f ? copysign(M_PI / 2.0f, sinp) : asin(sinp);

    float siny_cosp = 2.0f * (q.w * q.z + q.x * q.y);
    float cosy_cosp = 1.0f - 2.0f * (q.y * q.y + q.z * q.z);
    float yaw = atan2(siny_cosp, cosy_cosp);

    return glm::vec3(roll, pitch, yaw);
}
FreeList::FreeList(unsigned short int size_of_type, unsigned short int num): head(new void*), next(new void*), size(size_of_type){// a pointer in the stack that points to a pointer in the heap(new void*)
    base = (char*)malloc(num * size_of_type);// FIXME: size_of_type have to be at least size of a pointer(8 in here)
    for (int i = 0; i < num - 1; ++i)
        *(void**)(base + i * size_of_type) = (void*)(base + (i + 1) * size_of_type);
    *(void**)(base + (num - 1) * size_of_type) = nullptr;
    *head = (void**)base;
    *next = *head;
}
void* FreeList::GetPlace(){
    void* temp = *next;
    *next = *(void**)*next;
    return temp;
}
void FreeList::Free(void* mem){
    void* temp = *next;
    *next = mem;
    *(void**)mem  = temp;
}
FreeList::~FreeList(){
    free(base);
    delete head;
    delete next;
}
void* FreeList::operator[](unsigned int index) {
    return (void*)(base + index * size);
}