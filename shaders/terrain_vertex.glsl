#version 330 core

layout (location = 0) in vec3 aPosition;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec3 aColor;

uniform mat4 uModel;
uniform mat4 uView;
uniform mat4 uProjection;
uniform vec3 uLightDir;
uniform vec3 uViewPos;

out vec3 FragColor;

void main() {
    vec4 worldPos = uModel * vec4(aPosition, 1.0);
    gl_Position = uProjection * uView * worldPos;

    vec3 normal = normalize(aNormal);
    vec3 lightDir = normalize(uLightDir);
    float nl = dot(normal, lightDir);

    // Soft diffuse + hemisphere ambient
    float diffuse = max(nl, 0.0) * 0.8;
    float hemi = 0.5 + 0.5 * normal.y;
    float ambient = mix(0.25, 0.45, hemi);

    vec3 color = aColor * (ambient + diffuse);

    // subtle rim from view
    vec3 viewDir = normalize(uViewPos - worldPos.xyz);
    float rim = pow(1.0 - max(dot(viewDir, normal), 0.0), 3.0) * 0.15;
    color += vec3(0.5, 0.6, 0.8) * rim;

    FragColor = color;
}
