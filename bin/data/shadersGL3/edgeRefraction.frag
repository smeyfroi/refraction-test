#version 410 core

in vec2 fragTexCoord;
out vec4 fragColor;

uniform sampler2D backgroundTex;
uniform vec4 rectBounds;            // Still in pixel coordinates
uniform float edgeThickness;        // In pixels
uniform float refractionStrength;
uniform vec2 screenSize;            // Screen dimensions for conversion

void main() {
    vec2 distortedUV = fragTexCoord;
    
    // Convert pixel-space bounds to normalized coordinates
    float left = rectBounds.x / screenSize.x;
    float top = rectBounds.y / screenSize.y;
    float right = (rectBounds.x + rectBounds.z) / screenSize.x;
    float bottom = (rectBounds.y + rectBounds.w) / screenSize.y;
    
    // Convert edge thickness to normalized space
    float edgeThicknessNormX = edgeThickness / screenSize.x;
    float edgeThicknessNormY = edgeThickness / screenSize.y;
    
    // Check if pixel is inside rectangle
    if (fragTexCoord.x >= left && fragTexCoord.x <= right &&
        fragTexCoord.y >= top && fragTexCoord.y <= bottom) {
        
        // Calculate distance to each edge in normalized space
        float distLeft = fragTexCoord.x - left;
        float distRight = right - fragTexCoord.x;
        float distTop = fragTexCoord.y - top;
        float distBottom = bottom - fragTexCoord.y;
        
        // Find minimum distance
        float minDistX = min(distLeft, distRight);
        float minDistY = min(distTop, distBottom);
        float minDist = min(minDistX, minDistY);
        
        // Use average edge thickness for isotropic effect
        float avgEdgeThickness = (edgeThicknessNormX + edgeThicknessNormY) * 0.5;
        
        // Apply refraction only within edge threshold
        if (minDist < avgEdgeThickness) {
            float edgePercent = 1.0 - (minDist / avgEdgeThickness);
            float falloff = pow(edgePercent, 3.0);
            
            vec2 distortionDir = vec2(0.0);
            
            // Determine which edge
            if (minDist == distLeft) {
                distortionDir = vec2(edgeThicknessNormX, 0.0);
            }
            else if (minDist == distRight) {
                distortionDir = vec2(-edgeThicknessNormX, 0.0);
            }
            else if (minDist == distTop) {
                distortionDir = vec2(0.0, edgeThicknessNormY);
            }
            else if (minDist == distBottom) {
                distortionDir = vec2(0.0, -edgeThicknessNormY);
            }
            
            // Handle corners
            if (minDistX < edgeThicknessNormX && minDistY < edgeThicknessNormY) {
                vec2 cornerDir = vec2(0.0);
                if (distLeft < distRight) cornerDir.x = edgeThicknessNormX;
                else cornerDir.x = -edgeThicknessNormX;
                if (distTop < distBottom) cornerDir.y = edgeThicknessNormY;
                else cornerDir.y = -edgeThicknessNormY;
                
                distortionDir = normalize(cornerDir) * avgEdgeThickness;
                
                float cornerFalloff = min(minDistX / edgeThicknessNormX,
                                         minDistY / edgeThicknessNormY);
                falloff = pow(1.0 - cornerFalloff, 3.0);
            }
            
            // Apply distortion
            float distortionAmount = falloff * refractionStrength;
            distortedUV = fragTexCoord + normalize(distortionDir) * distortionAmount * 0.05;
            
            // Clamp to valid texture range
            distortedUV = clamp(distortedUV, vec2(0.0), vec2(1.0));
        }
    }
    
    // Sample texture
    fragColor = texture(backgroundTex, distortedUV);
}
