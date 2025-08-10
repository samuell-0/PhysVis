#include "math.h"

EulerAngle::EulerAngle(float heading, float pitch, float bank)
    : heading(heading), pitch(pitch), bank(bank) {}
EulerAngle::EulerAngle(glm::mat4 rotationMatrix){}
EulerAngle::EulerAngle(Quaternion quaternion) {}

Quaternion::Quaternion(float x, float y, float z, float w)
    : x(x), y(y), z(z), w(w) {}
Quaternion::Quaternion(EulerAngle eulerAngle) {}
Quaternion::Quaternion(glm::mat4 rotationMatrix) {}
Quaternion::Quaternion(glm::vec3 vec){}

glm::mat3  Quaternion::ToMatrix() const{return glm::mat3(0.0f);}

void       Quaternion::operator-() const{}
Quaternion Quaternion::Inverse() const{return Quaternion(glm::vec3(glm::vec3(0)));}
Quaternion Quaternion::Exp() const{return Quaternion(glm::vec3(glm::vec3(0)));}
Quaternion Quaternion::Log() const{return Quaternion(glm::vec3(glm::vec3(0)));}
Quaternion Quaternion::operator+(const Quaternion& other) const{return Quaternion(glm::vec3(glm::vec3(0)));}
Quaternion Quaternion::operator*(const Quaternion& other) const{return Quaternion(glm::vec3(glm::vec3(0)));}
Quaternion Quaternion::operator*(const float scalar) const{return Quaternion(glm::vec3(glm::vec3(0)));}
Quaternion Quaternion::operator&(const Quaternion& other) const{return Quaternion(glm::vec3(glm::vec3(0)));}
Quaternion Quaternion::operator-(const Quaternion& other) const{return Quaternion(glm::vec3(glm::vec3(0)));}
Quaternion Quaternion::Conjugate() const{return Quaternion(glm::vec3(glm::vec3(0)));}

Quaternion Quaternion::Slerp(const Quaternion& other, float t) const{return Quaternion(glm::vec3(glm::vec3(0)));}
Quaternion Quaternion::Nlerp(const Quaternion& other, float t) const{return Quaternion(glm::vec3(glm::vec3(0)));}
Quaternion Quaternion::Lerp(const Quaternion& other, float t) const{return Quaternion(glm::vec3(glm::vec3(0)));}
glm::vec3  Quaternion::Rotate(const glm::vec3& vec) const{return glm::vec3(0);}
glm::mat4  Quaternion::ToMat4() const{return glm::mat4(0);}
EulerAngle Quaternion::ToEuler() const{return EulerAngle(0, 0, 0);}
float      Quaternion::Length() const{return 0;}
Quaternion Quaternion::Normalize() const{return Quaternion(glm::vec3(glm::vec3(0)));}