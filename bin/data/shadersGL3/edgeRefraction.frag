#version 410 core

in vec2 fragTexCoord;
out vec4 fragColor;

uniform sampler2D backgroundTex;
uniform vec4 rectBoundsNorm;        // Rectangle bounds in normalized 0-1 space
uniform float edgeThicknessNorm;    // Edge thickness in normalized space
uniform float refractionStrength;

void main() {
    vec2 distortedUV = fragTexCoord;
    
    float left = rectBoundsNorm.x;
    float top = rectBoundsNorm.y;
    float right = rectBoundsNorm.x + rectBoundsNorm.z;
    float bottom = rectBoundsNorm.y + rectBoundsNorm.w;
    
    // Check if pixel is inside rectangle
    if (fragTexCoord.x >= left && fragTexCoord.x <= right &&
        fragTexCoord.y >= top && fragTexCoord.y <= bottom) {
        
        // Calculate distance to each edge
        float distLeft = fragTexCoord.x - left;
        float distRight = right - fragTexCoord.x;
        float distTop = fragTexCoord.y - top;
        float distBottom = bottom - fragTexCoord.y;
        
        float minDistX = min(distLeft, distRight);
        float minDistY = min(distTop, distBottom);
        float minDist = min(minDistX, minDistY);
        
        // Apply refraction only within edge threshold
        if (minDist < edgeThicknessNorm) {
            float edgePercent = 1.0 - (minDist / edgeThicknessNorm);
            float falloff = pow(edgePercent, 3.0);
            
            vec2 distortionDir = vec2(0.0);
            
            // Determine which edge we're closest to
            if (minDist == distLeft) {
                distortionDir = vec2(1.0, 0.0);  // Push right (inward)
            }
            else if (minDist == distRight) {
                distortionDir = vec2(-1.0, 0.0);  // Push left (inward)
            }
            else if (minDist == distTop) {
                distortionDir = vec2(0.0, 1.0);  // Push down (inward)
            }
            else if (minDist == distBottom) {
                distortionDir = vec2(0.0, -1.0);  // Push up (inward)
            }
            
            // Handle corner regions - blend both directions
            if (minDistX < edgeThicknessNorm && minDistY < edgeThicknessNorm) {
                vec2 cornerDir = vec2(0.0);
                if (distLeft < distRight) cornerDir.x = 1.0;
                else cornerDir.x = -1.0;
                if (distTop < distBottom) cornerDir.y = 1.0;
                else cornerDir.y = -1.0;
                
                distortionDir = normalize(cornerDir);
                
                // Stronger falloff for corners to create rounded effect
                float cornerFalloff = min(minDistX / edgeThicknessNorm,
                                         minDistY / edgeThicknessNorm);
                falloff = pow(1.0 - cornerFalloff, 3.0);
            }
            
            // Apply distortion perpendicular to edge
            float distortionAmount = falloff * refractionStrength * edgeThicknessNorm;
            distortedUV = fragTexCoord + distortionDir * distortionAmount;
            
            // Clamp to valid texture range
            distortedUV = clamp(distortedUV, vec2(0.0), vec2(1.0));
        }
    }
    
    // Sample background texture at distorted coordinates
    fragColor = texture(backgroundTex, distortedUV);
}
