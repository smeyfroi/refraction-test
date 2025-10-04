#version 410 core

in vec4 position;
in vec2 instanceCenter;
in vec2 instanceHalfSize;
in float instanceAngle;
in vec4 instanceColor;

uniform mat4 modelViewProjectionMatrix;
uniform vec2 resolution;

out vec2 fragTexCoord;
out vec2 rectCenter;
out vec2 rectHalfSize;
out float rectAngle;
out vec4 rectColor;

mat2 rotate2D(float angle) {
  float c = cos(angle);
  float s = sin(angle);
  return mat2(c, -s, s, c);
}

void main() {
  rectCenter = instanceCenter;
  rectHalfSize = instanceHalfSize;
  rectAngle = instanceAngle;
  rectColor = instanceColor;
  
  mat2 rotation = rotate2D(instanceAngle);
  vec2 localPos = position.xy;
  
  float maxDim = max(instanceHalfSize.x, instanceHalfSize.y) + 60.0 / resolution.x;
  vec2 scaledPos = localPos * maxDim * 1.5;
  
  vec2 rotatedPos = rotation * scaledPos;
  
  vec2 worldPos = instanceCenter + rotatedPos;
  vec2 screenPos = (worldPos * 2.0 - 1.0) * vec2(1.0, -1.0);
  
  gl_Position = vec4(screenPos, 0.0, 1.0);
  fragTexCoord = worldPos;
}
