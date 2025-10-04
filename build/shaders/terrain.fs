#version 330 core
out vec4 FragColor;

in vec3 FragPos;
in vec3 Normal;
in vec2 TexCoord;
in float Height;

uniform sampler2D grassTexture;
uniform sampler2D rockTexture;
uniform sampler2D snowTexture;

uniform vec3 lightDirection;
uniform vec3 lightColor;
uniform vec3 viewPos;

void main() {
    // Normalize the normal vector
    vec3 norm = normalize(Normal);
    
    // Calculate lighting
    vec3 lightDir = normalize(-lightDirection);
    
    // Ambient lighting
    float ambientStrength = 0.3;
    vec3 ambient = ambientStrength * lightColor;
    
    // Diffuse lighting
    float diff = max(dot(norm, lightDir), 0.0);
    vec3 diffuse = diff * lightColor;
    
    // Specular lighting (Blinn-Phong)
    float specularStrength = 0.5;
    vec3 viewDir = normalize(viewPos - FragPos);
    vec3 halfwayDir = normalize(lightDir + viewDir);
    float spec = pow(max(dot(norm, halfwayDir), 0.0), 64);
    vec3 specular = specularStrength * spec * lightColor;
    
    // Height-based texture blending
    vec3 grassColor = texture(grassTexture, TexCoord * 16.0).rgb;
    vec3 rockColor = texture(rockTexture, TexCoord * 8.0).rgb;
    vec3 snowColor = texture(snowTexture, TexCoord * 4.0).rgb;
    
    vec3 finalColor;
    
    // Blend textures based on height
    if (Height < -5.0) {
        // Low areas - mostly grass
        finalColor = grassColor;
    }
    else if (Height < 5.0) {
        // Mid areas - blend grass and rock
        float blend = (Height + 5.0) / 10.0;
        finalColor = mix(grassColor, rockColor, blend);
    }
    else if (Height < 15.0) {
        // High areas - blend rock and snow
        float blend = (Height - 5.0) / 10.0;
        finalColor = mix(rockColor, snowColor, blend);
    }
    else {
        // Very high areas - mostly snow
        finalColor = snowColor;
    }
    
    // Add some variation based on slope (steeper = more rocky)
    float slope = 1.0 - abs(dot(norm, vec3(0.0, 1.0, 0.0)));
    if (slope > 0.3 && Height > -5.0) {
        finalColor = mix(finalColor, rockColor, slope * 0.5);
    }
    
    // Apply lighting
    vec3 result = (ambient + diffuse + specular) * finalColor;
    
    // Add fog for distant terrain
    float distance = length(viewPos - FragPos);
    float fogFactor = exp(-distance * 0.001);
    fogFactor = clamp(fogFactor, 0.0, 1.0);
    vec3 fogColor = vec3(0.5, 0.7, 1.0); // Sky blue
    result = mix(fogColor, result, fogFactor);
    
    FragColor = vec4(result, 1.0);
}
