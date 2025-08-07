#version 460 core
out vec4 FragColor;
in vec3 Normal;
in vec3 FragPos;
in vec2 TexCoord;
uniform sampler2D utex;
uniform vec3 ObjColor;
uniform vec3 CamPos;

const float specularStrength = 0.5;
const float ambientStrength = 0.2;

struct PointLight{
    vec3 lightPos;
    vec3 lightColor;

    float constant;
    float linear;
    float quadratic;
};

#define NR_POINT_LIGHTS 2
uniform PointLight pointLights[2];
vec3 CalculatePointLighting(PointLight light, vec3 norm, vec3 viewerRay, vec3 fragPos);

void main(){
    vec3 norm = normalize(Normal);

    vec3 viewerRay = normalize(CamPos - FragPos);
    vec3 result = vec3(0.0, 0.0, 0.0);

    for (int i = 0; i < NR_POINT_LIGHTS; ++i){
        result += CalculatePointLighting(pointLights[i], norm, viewerRay, FragPos);
    }
    FragColor = vec4(result, 1) ;//+ texture(utex, TexCoord);
}

vec3 CalculatePointLighting(PointLight light, vec3 norm, vec3 viewerRay, vec3 fragPos){

    vec3 ambient = ambientStrength  * light.lightColor * ObjColor;

    vec3 LightDir = normalize(light.lightPos - fragPos);
    float cosine = max(dot(norm, LightDir), 0.0);
    vec3 diffuse = cosine * light.lightColor * ObjColor;

    vec3 reflectedRay =  reflect(-LightDir, norm);
    vec3 specular = specularStrength * light.lightColor * ObjColor * pow(max(dot(viewerRay, reflectedRay), 0.0), 32);

    float distance = length(light.lightPos - fragPos);
    float attenuation = 1.0 / (light.constant + light.linear * distance + light.quadratic * (distance * distance));

    return (ambient + diffuse + specular) * attenuation;
}