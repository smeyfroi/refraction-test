#version 410 core

in vec4 position;
in vec2 texcoord;

uniform mat4 modelViewProjectionMatrix;
uniform mat4 modelMatrix;
uniform vec2 resolution;

out vec2 fragTexCoord;
out vec2 screenPos;
out vec2 localPos;

void main() {
    gl_Position = modelViewProjectionMatrix * position;
    
    vec4 worldPos = modelMatrix * position;
    fragTexCoord = vec2(worldPos.x / resolution.x, worldPos.y / resolution.y);
    
    screenPos = gl_Position.xy / gl_Position.w * 0.5 + 0.5;
    localPos = position.xy;
}
