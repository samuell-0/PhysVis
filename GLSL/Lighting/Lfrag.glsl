#version 460 core
out vec4 FragColor;
in vec2 TexCoord;
uniform vec3 ObjColor;
uniform vec3 LigColor;

void main(){
    FragColor = vec4(LigColor * ObjColor, 1.0);
}