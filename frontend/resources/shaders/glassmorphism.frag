#version 450 core

// Qt 6.11 Glassmorphism Fragment Shader
// Creates modern glassmorphism effects with blur and transparency

in vec2 fragTexCoord;
in vec4 fragColor;

out vec4 outColor;

uniform sampler2D textureSampler;
uniform vec2 resolution;
uniform float blurRadius;
uniform float opacity;
uniform float time;
uniform vec3 accentColor;
uniform float glowIntensity;
uniform bool enableColorEffect;
uniform float brightness;
uniform float contrast;
uniform float saturation;

// Utility functions
float random(vec2 st) {
    return fract(sin(dot(st.xy, vec2(12.9898, 78.233))) * 43758.5453123);
}

float noise(vec2 st) {
    vec2 i = floor(st);
    vec2 f = fract(st);
    
    float a = random(i);
    float b = random(i + vec2(1.0, 0.0));
    float c = random(i + vec2(0.0, 1.0));
    float d = random(i + vec2(1.0, 1.0));
    
    vec2 u = f * f * (3.0 - 2.0 * f);
    
    return mix(a, b, u.x) + (c - a) * u.y * (1.0 - u.x) + (d - b) * u.x * u.y;
}

// Box blur function
vec4 boxBlur(sampler2D tex, vec2 uv, vec2 texelSize, float radius) {
    vec4 color = vec4(0.0);
    int samples = 0;
    
    float radiusPixels = radius * max(resolution.x, resolution.y);
    
    for (float x = -radiusPixels; x <= radiusPixels; x += 1.0) {
        for (float y = -radiusPixels; y <= radiusPixels; y += 1.0) {
            vec2 offset = vec2(x, y) * texelSize;
            color += texture(tex, uv + offset);
            samples++;
        }
    }
    
    return color / float(samples);
}

// Gaussian blur function
vec4 gaussianBlur(sampler2D tex, vec2 uv, vec2 texelSize, float radius) {
    vec4 color = vec4(0.0);
    float totalWeight = 0.0;
    
    float radiusPixels = radius * max(resolution.x, resolution.y);
    
    for (float x = -radiusPixels; x <= radiusPixels; x += 1.0) {
        for (float y = -radiusPixels; y <= radiusPixels; y += 1.0) {
            vec2 offset = vec2(x, y) * texelSize;
            float distance = length(vec2(x, y));
            float weight = exp(-(distance * distance) / (2.0 * radius * radius));
            
            color += texture(tex, uv + offset) * weight;
            totalWeight += weight;
        }
    }
    
    return color / totalWeight;
}

// Glassmorphism gradient function
vec3 glassGradient(vec2 uv, float time) {
    // Animated gradient for modern glassmorphism
    vec3 color1 = vec3(0.2, 0.3, 0.8);  // Blue
    vec3 color2 = vec3(0.8, 0.2, 0.6);  // Pink
    vec3 color3 = vec3(0.2, 0.8, 0.6);  // Cyan
    
    float noise1 = noise(uv * 2.0 + time * 0.1);
    float noise2 = noise(uv * 3.0 + time * 0.15);
    float noise3 = noise(uv * 4.0 + time * 0.2);
    
    vec3 gradient = mix(color1, color2, noise1);
    gradient = mix(gradient, color3, noise2);
    
    return gradient * (0.8 + noise3 * 0.2);
}

// Glow effect function
vec3 glowEffect(vec3 color, vec3 glowColor, float intensity) {
    float glowAmount = intensity * 0.5;
    return color + glowColor * glowAmount;
}

// Color effect function
vec3 applyColorEffects(vec3 color) {
    // Brightness
    color *= brightness;
    
    // Contrast
    color = (color - 0.5) * contrast + 0.5;
    
    // Saturation
    float gray = dot(color, vec3(0.299, 0.587, 0.114));
    color = mix(vec3(gray), color, saturation);
    
    return clamp(color, 0.0, 1.0);
}

// Main fragment shader
void main() {
    vec2 uv = fragTexCoord;
    vec2 texelSize = 1.0 / resolution;
    
    // Sample the texture
    vec4 originalColor = texture(textureSampler, uv);
    
    // Apply blur for glassmorphism effect
    vec4 blurredColor;
    if (blurRadius > 0.0) {
        // Use Gaussian blur for better quality
        blurredColor = gaussianBlur(textureSampler, uv, texelSize, blurRadius);
    } else {
        blurredColor = originalColor;
    }
    
    // Create glassmorphism gradient
    vec3 glassColor = glassGradient(uv, time);
    
    // Mix with original color
    vec3 finalColor = mix(blurredColor.rgb, glassColor, 0.3);
    
    // Add accent color glow
    if (glowIntensity > 0.0) {
        finalColor = glowEffect(finalColor, accentColor, glowIntensity);
    }
    
    // Apply color effects if enabled
    if (enableColorEffect) {
        finalColor = applyColorEffects(finalColor);
    }
    
    // Apply opacity
    finalColor *= opacity;
    
    // Add subtle noise for glass texture
    float noiseValue = noise(uv * 10.0 + time * 0.05);
    finalColor += noiseValue * 0.02;
    
    // Add edge highlight
    vec2 edgeDistance = min(uv, 1.0 - uv);
    float edgeFactor = min(edgeDistance.x, edgeDistance.y);
    float edgeHighlight = smoothstep(0.0, 0.05, edgeFactor);
    
    finalColor = mix(finalColor, finalColor * 1.2, 1.0 - edgeHighlight);
    
    // Output final color
    outColor = vec4(finalColor, originalColor.a * opacity);
}
