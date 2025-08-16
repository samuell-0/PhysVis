#include "utility.h"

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
