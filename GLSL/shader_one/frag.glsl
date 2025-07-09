#version 460 core
out vec4 FragColor;
in vec2 TexCoord;
uniform sampler2D utex;
uniform sampler2D utex1;

void main(){
    FragColor = texture(utex, TexCoord);
}