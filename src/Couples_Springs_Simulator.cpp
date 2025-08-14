#include <iostream>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>
class M{
    public:
        glm::quat q = glm::quat(1, 0, 0, 0);
        glm::mat4 g(){
            return glm::mat4_cast(q);
        }
        M(){}

};
int main(){
    M m = M();
    m.g();
    return 1;
}