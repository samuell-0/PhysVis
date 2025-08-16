#pragma once
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>
// OBSOLUTE: we can use glm::EulerAngles instead
glm::vec3 QuaternionToEuler(const glm::quat& q);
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