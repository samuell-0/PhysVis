#version 460 core
out vec4 FragColor;
in vec3 Normal;
in vec3 FragPos;
in vec2 TexCoord;
uniform vec3 LightPos;
uniform vec3 ObjColor;
uniform vec3 LigColor;

void main(){
    vec3 LightDir = normalize(LightPos - FragPos);
    vec3 norm = normalize(Normal);
    float cosine = max(dot(norm, LightDir), 0.0);
    vec3 diffuse = cosine * LigColor;
    vec3 ambient = 0.3 * LigColor;
    FragColor = vec4((diffuse + ambient) * ObjColor, 1.0);
}