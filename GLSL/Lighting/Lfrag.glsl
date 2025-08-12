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
uniform float shininess = 32.0;
uniform float objAlpha = 1.0;

struct PointLight {
    vec3 lightPos;
    vec3 lightColor;
    float constant;
    float linear;
    float quadratic;
};

#define NR_POINT_LIGHTS 2
uniform PointLight pointLights[NR_POINT_LIGHTS];
vec3 CalculatePointLighting(PointLight light, vec3 norm, vec3 viewerRay, vec3 fragPos);

void main() {
    vec3 norm = normalize(Normal);
    vec3 viewerRay = normalize(CamPos - FragPos);
    vec3 result = vec3(0.0);

    result += CalculatePointLighting(pointLights[0], norm, viewerRay, FragPos);
    result += CalculatePointLighting(pointLights[1], norm, viewerRay, FragPos);

    FragColor = vec4(result, objAlpha); // + texture(utex, TexCoord);
    // FragColor = vec4(ObjColor, 1.0);
}

vec3 CalculatePointLighting(PointLight light, vec3 norm, vec3 viewerRay, vec3 fragPos) {
    vec3 ambient = ambientStrength * clamp(light.lightColor, 0.0, 1.0) * clamp(ObjColor, 0.0, 1.0);

    vec3 lightDir = normalize(light.lightPos - fragPos);
    float cosine = max(dot(norm, lightDir), 0.0);
    vec3 diffuse = cosine * clamp(light.lightColor, 0.0, 1.0) * clamp(ObjColor, 0.0, 1.0);

    vec3 reflectedRay = reflect(-lightDir, norm);
    vec3 specular = specularStrength * clamp(light.lightColor, 0.0, 1.0) * clamp(ObjColor, 0.0, 1.0) * pow(max(dot(viewerRay, reflectedRay), 0.0), shininess);

    float distance = length(light.lightPos - fragPos);
    float attenuation = 1.0 / max(0.0001, light.constant + light.linear * distance + light.quadratic * (distance * distance));

    return (ambient + diffuse + specular) * attenuation;
}