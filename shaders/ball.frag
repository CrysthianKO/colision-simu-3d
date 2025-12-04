#version 330 core
out vec4 FragColor;

in vec3 vFragPos;
in vec3 vNormal;
in vec2 vTexCoord;

uniform vec3 lightPos;      // The light's position in world space
uniform vec3 viewPos;       // The camera's position in world space
uniform vec3 lightColor;    // The color of the light
uniform sampler2D ourTexture; // The texture sampler
uniform float alphaValue;

void main()
{
    vec3 objectColor = texture(ourTexture, vTexCoord).rgb;

    float ambientStrength = 0.1;
    vec3 ambient = ambientStrength * lightColor;

    vec3 norm = normalize(vNormal); 
    vec3 lightDir = normalize(lightPos - vFragPos); 
    
    float diff = max(dot(norm, lightDir), 0.0);
    vec3 diffuse = diff * lightColor;

    float specularStrength = 0.5;
    vec3 viewDir = normalize(viewPos - vFragPos); 
    
    vec3 halfwayDir = normalize(lightDir + viewDir);
    float spec = pow(max(dot(norm, halfwayDir), 0.0), 32.0);
    vec3 specular = specularStrength * spec * lightColor;

    vec3 result = (ambient + diffuse + specular) * objectColor;
    
    FragColor = vec4(result, alphaValue);
}