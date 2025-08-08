#pragma once
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <iostream>
#include <algorithm>
#include <memory.h>
#include <unordered_map>

class EulerAngle;
class Quaternion;
// Class to represent a 3D vector
class EulerAngle {
public:
    float heading;   // Rotation around the Y-axis
        float pitch;    // Rotation around the X-axis
            float bank;     // Rotation around the Z-axis
    
    EulerAngle(float heading, float pitch, float bank);
    EulerAngle(glm::mat4 rotationMatrix);
    EulerAngle(Quaternion quaternion);
};

// Class to represent a quaternion, which is used for 3D rotations
class Quaternion {
public:
    float x;  // X component of the quaternion
    float y;  // Y component of the quaternion
    float z;  // Z component of the quaternion
    float w;  // W component of the quaternion

    Quaternion(float x, float y, float z, float w);
    Quaternion(EulerAngle eulerAngle);
    Quaternion(glm::mat4 rotationMatrix);

    // Convertion staff
};