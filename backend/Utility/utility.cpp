#include "utility.h"
#include <iostream>
#include <string>
#include <cstring>
FreeList::FreeList(unsigned short int size_of_type, unsigned short int num): head(new void*), next(new void*), size(size_of_type){// a pointer in the stack that points to a pointer in the heap(new void*)
    base = (char*)malloc(num * size_of_type);// FIXME: size_of_type have to be at least size of a pointer(8 in here)
    for (int i = 0; i < num - 1; ++i)
        *(void**)(base + i * size_of_type) = (void*)(base + (i + 1) * size_of_type);
    *(void**)(base + (num - 1) * size_of_type) = nullptr;
    *head = (void**)base;
    *next = *head;
}
void* FreeList::GetMem(){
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
