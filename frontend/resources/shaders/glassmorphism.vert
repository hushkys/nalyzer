#version 450 core

// Qt 6.11 Glassmorphism Vertex Shader
// Handles vertex transformations and passes data to fragment shader

layout(location = 0) in vec3 position;
layout(location = 1) in vec2 texCoord;
layout(location = 2) in vec3 normal;
layout(location = 3) in vec4 color;

// Output to fragment shader
out vec2 fragTexCoord;
out vec4 fragColor;
out vec3 fragNormal;
out vec3 fragPosition;

// Uniforms
uniform mat4 modelMatrix;
uniform mat4 viewMatrix;
uniform mat4 projectionMatrix;
uniform mat3 normalMatrix;
uniform float time;
uniform vec2 resolution;
uniform float distortion;
uniform bool enableWaveEffect;
uniform bool enableRotationEffect;

// Wave effect parameters
uniform float waveAmplitude;
uniform float waveFrequency;
uniform float waveSpeed;

// Rotation effect parameters
uniform float rotationSpeed;
uniform vec3 rotationAxis;

// Utility function for wave distortion
vec3 applyWaveEffect(vec3 pos, float time) {
    if (!enableWaveEffect) {
        return pos;
    }
    
    float wave = sin(pos.x * waveFrequency + time * waveSpeed) * waveAmplitude;
    float wave2 = cos(pos.y * waveFrequency * 1.5 + time * waveSpeed * 0.8) * waveAmplitude * 0.5;
    
    return vec3(
        pos.x,
        pos.y + wave + wave2,
        pos.z + sin(pos.x * waveFrequency * 2.0 + time * waveSpeed * 1.2) * waveAmplitude * 0.3
    );
}

// Utility function for rotation effect
vec3 applyRotationEffect(vec3 pos, float time) {
    if (!enableRotationEffect) {
        return pos;
    }
    
    float angle = time * rotationSpeed;
    
    // Create rotation matrix around custom axis
    float c = cos(angle);
    float s = sin(angle);
    float t = 1.0 - c;
    
    vec3 axis = normalize(rotationAxis);
    float x = axis.x;
    float y = axis.y;
    float z = axis.z;
    
    mat3 rotationMatrix = mat3(
        t * x * x + c,     t * x * y - s * z, t * x * z + s * y,
        t * x * y + s * z, t * y * y + c,     t * y * z - s * x,
        t * x * z - s * y, t * y * z + s * x, t * z * z + c
    );
    
    return rotationMatrix * pos;
}

// Main vertex shader
void main() {
    vec3 transformedPosition = position;
    
    // Apply wave effect
    transformedPosition = applyWaveEffect(transformedPosition, time);
    
    // Apply rotation effect
    transformedPosition = applyRotationEffect(transformedPosition, time);
    
    // Apply distortion
    if (distortion > 0.0) {
        float distortionAmount = sin(time * 2.0) * distortion;
        transformedPosition.x *= 1.0 + distortionAmount;
        transformedPosition.y *= 1.0 - distortionAmount * 0.5;
    }
    
    // Transform position to world space
    vec4 worldPosition = modelMatrix * vec4(transformedPosition, 1.0);
    fragPosition = worldPosition.xyz;
    
    // Transform to view space
    vec4 viewPosition = viewMatrix * worldPosition;
    
    // Transform to clip space
    gl_Position = projectionMatrix * viewPosition;
    
    // Pass through texture coordinates
    fragTexCoord = texCoord;
    
    // Pass through color with potential modifications
    fragColor = color;
    
    // Add time-based color modulation
    float colorModulation = sin(time * 1.5) * 0.1 + 1.0;
    fragColor.rgb *= colorModulation;
    
    // Transform normal to world space
    fragNormal = normalMatrix * normal;
    
    // Add subtle vertex animation
    float vertexAnimation = sin(time * 3.0 + length(position)) * 0.02;
    gl_Position.y += vertexAnimation;
    
    // Pass through additional data for advanced effects
    vec2 screenPosition = gl_Position.xy / gl_Position.w;
    screenPosition = screenPosition * 0.5 + 0.5;
    
    // Add screen-space distortion
    if (distortion > 0.0) {
        vec2 distortionOffset = vec2(
            sin(time * 4.0 + screenPosition.y * 10.0) * distortion * 0.01,
            cos(time * 3.5 + screenPosition.x * 10.0) * distortion * 0.01
        );
        fragTexCoord += distortionOffset;
    }
}
