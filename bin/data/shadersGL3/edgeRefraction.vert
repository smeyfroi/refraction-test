#version 410 core

in vec4 position;

uniform mat4 modelViewProjectionMatrix;

out vec2 fragTexCoord;
out vec2 localPos;

void main() {
    vec4 screenPos = modelViewProjectionMatrix * position;
    gl_Position = screenPos;
    
    vec2 ndcPos = screenPos.xy / screenPos.w;
    fragTexCoord = ndcPos * 0.5 + 0.5;
    fragTexCoord.y = 1.0 - fragTexCoord.y;
    
    localPos = position.xy;
}
