#version 330 core

layout (location = 0) in vec3 aPosition;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in float aDiffuse;

uniform mat4 uModel;
uniform mat4 uView;
uniform mat4 uProjection;
uniform vec3 uLightDir;
uniform vec3 uViewPos;
uniform vec3 uObjectColor;

out vec3 FragColor;

void main() {
    gl_Position = uProjection * uView * uModel * vec4(aPosition, 1.0);
    
    vec3 normal = normalize(aNormal);
    vec3 lightDir = normalize(uLightDir);
    float diff = max(dot(normal, lightDir), 0.0);
    
    vec3 color = uObjectColor * (0.3 + diff * 0.7);
    FragColor = color;
}
