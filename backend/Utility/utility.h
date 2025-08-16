#pragma once
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>
// OBSOLUTE: we can use glm::EulerAngles instead
glm::vec3 QuaternionToEuler(const glm::quat& q);
// DIRTY
template<typename arrType>
void CompactArray(arrType** arr, int size){
    int insertPos = 0;
    for (int i = 0; i < size; ++i)
        if (arr[i])
            arr[insertPos++] = arr[i];
    for (; insertPos < (size - 1);)
        arr[insertPos++] = nullptr;
}