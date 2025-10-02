#version 410 core

layout(location = 0) in vec3 position;
layout(location = 1) in vec2 texcoord;

uniform mat4 modelViewProjectionMatrix;
uniform mat4 modelViewMatrix;
uniform vec2 screenSize;

out vec2 fragTexCoord;

void main() {
    // Use the actual vertex position (in screen space) to calculate UVs
    // position.xy is already in pixel coordinates
    fragTexCoord = position.xy / screenSize;
    
    gl_Position = modelViewProjectionMatrix * vec4(position, 1.0);
}
