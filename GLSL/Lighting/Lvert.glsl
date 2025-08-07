#version 460 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec2 aTexCoord;
uniform mat4 transform;
uniform mat4 Model;
uniform mat3 NormalMatrix;
out vec3 FragPos;
out vec3 Normal;
out vec2 TexCoord;
void main(){
    gl_Position = transform * Model * vec4(aPos, 1.0f);
    FragPos = vec3(Model * vec4(aPos, 1.0f));
    Normal = normalize(NormalMatrix * aNormal);
    TexCoord = aTexCoord;
}