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
class EulerAngle {
    public:
        float heading;   // Rotation around the Y-axis
            float pitch;    // Rotation around the X-axis
                float bank;     // Rotation around the Z-axis
        
        EulerAngle(float heading, float pitch, float bank);
        EulerAngle(glm::mat4 rotationMatrix);
        EulerAngle(Quaternion quaternion);
};

class Quaternion {
    public:
        glm::vec3 v;
        float w;

        Quaternion(float x, float y, float z, float w);
        Quaternion(glm::vec3 _v, float w);
        Quaternion(EulerAngle eulerAngle);
        Quaternion(glm::mat4 rotationMatrix);
        Quaternion(glm::vec3 vec);
        
        glm::mat3  ToMatrix() const;
        
        void       operator-() const;
        Quaternion Inverse() const; // Inverse of the quaternion
        Quaternion Exp() const; // Exponential of the quaternion
        Quaternion Log() const; // Logarithm of the quaternion
        Quaternion operator+(const Quaternion& other) const; // Quaternion addition
        Quaternion operator*(const Quaternion& other) const; // Quaternion dot product
        Quaternion operator*(const float scalar) const;      // Quaternion scalar multiplication
        Quaternion operator&(const Quaternion& other) const; // Quaternion cross product
        Quaternion operator-(const Quaternion& other) const; // Quaternion Difference
        Quaternion Conjugate() const; // Conjugate of the quaternion

        Quaternion Slerp(const Quaternion& other, float t) const; // Spherical linear interpolation
        Quaternion Nlerp(const Quaternion& other, float t) const; // Normalized linear interpolation
        Quaternion Lerp(const Quaternion& other, float t) const;  // Linear interpolation
        glm::vec3  Rotate(const glm::vec3& vec) const; // Rotate a vector by the quaternion
        glm::mat4  ToMat4() const; // Convert quaternion to a 4x4 matrix
        EulerAngle ToEuler() const; // Convert quaternion to Euler angles
        float      Length() const; // Calculate the length of the quaternion
        Quaternion Normalize() const; // Normalize the quaternion


};