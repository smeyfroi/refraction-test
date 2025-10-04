#version 410 core

in vec4 position;

uniform mat4 modelViewProjectionMatrix;
uniform mat4 modelMatrix;
uniform vec2 resolution;

out vec2 fragTexCoord;
out vec2 localPos;

void main() {
    gl_Position = modelViewProjectionMatrix * position;
    
    vec4 worldPos = modelMatrix * position;
    fragTexCoord = vec2(worldPos.x / resolution.x, worldPos.y / resolution.y);
    
    localPos = position.xy;
}
