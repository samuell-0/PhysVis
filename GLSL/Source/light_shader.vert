#version 460 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec2 texP;
uniform mat4 transform;
uniform mat4 Model;
out vec2 TexCoord;
void main(){
gl_Position = transform * Model * vec4(aPos, 1.0f);
TexCoord = texP;
}