#version 460 core
out vec4 FragColor;
in vec3 Color;
in vec2 TexCoord;
uniform sampler2D utex;
uniform sampler2D utex1;

void main(){
    FragColor = mix(texture(utex, TexCoord), texture(utex1, TexCoord), 0.6) + vec4(Color, 1);
}