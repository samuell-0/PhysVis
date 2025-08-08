#include "math.h"

EulerAngle::EulerAngle(float heading, float pitch, float bank)
    : heading(heading), pitch(pitch), bank(bank) {}
EulerAngle::EulerAngle(glm::mat4 rotationMatrix){}
EulerAngle::EulerAngle(Quaternion quaternion) {}


Quaternion::Quaternion(float x, float y, float z, float w)
    : x(x), y(y), z(z), w(w) {}
Quaternion::Quaternion(EulerAngle eulerAngle) {}
Quaternion::Quaternion(glm::mat4 rotationMatrix) {}