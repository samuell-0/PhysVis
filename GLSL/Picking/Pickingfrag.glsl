#version 460 core
out vec4 FragColor;
uniform vec3 ObjColor;

void main(){
    FragColor = vec4(ObjColor, 1.0);
}