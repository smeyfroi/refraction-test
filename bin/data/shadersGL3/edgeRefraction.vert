#version 410 core

in vec4 position;
in vec2 texcoord;

uniform mat4 modelViewProjectionMatrix;

out vec2 fragTexCoord;

void main() {
    fragTexCoord = texcoord;
    gl_Position = modelViewProjectionMatrix * position;
}
