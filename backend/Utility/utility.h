#pragma once
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>
#include <functional>
#include <string>
extern std::function<void(std::string)> logCallBack;
extern std::string* logMessage;
// DIRTY
template<typename arrType>
void uCompactArray(arrType** arr, int size){
    int insertPos = 0;
    for (int i = 0; i < size; ++i)
        if (arr[i])
            arr[insertPos++] = arr[i];
    for (; insertPos < (size - 1);)
        arr[insertPos++] = nullptr;
}
// we need a function that change an intiger to char[] and char[] to int
// inline void uUpdatechildLabel(){
//     unsigned int id = SceneNode::selectedNode->childrenCount;
//     int i = 0;

//     do{
//         if( i > 20) break;
//         childLabel[i++] = (id % 10) + '0';
//         id /= 10;
//     } while(id > 0);
//     for (int j = 0; j < i / 2; ++j ){
//         char temp = childLabel[j];
//         childLabel[j] = childLabel[i - 1 - j];
//         childLabel[i - 1 - j] = temp;
//     }
// }

// struct FreeList{

// };

class FreeList{
    private:
        void** head;
        void** next;
        unsigned short int size;
    public:
        char*  base;
        // should be used so as to pass it in the new operator: new(freeList.GetPlace()) 'type label_'();
        // size_of_type: size of the type that will be stored in the freelist (usually sizeof(the type))
        // num: the maximum number of of elements you evision
        FreeList(unsigned short int size_of_type, unsigned short int num);
        ~FreeList();
        // returns a memory place in a preallocated block (list) with size given in the instantiation
        void* GetMem();
        // mem: a pointer to a memory block that was previously given by GetPlace()(the same as the one returned by new(GetPlace()) 'type label_'(); )
        // frees the memory block and adds it back to the freelist(last freed block will be the first to reused)
        void Free(void* mem);
        void* operator[](unsigned int index);
};

// void logCallBack(const char*);