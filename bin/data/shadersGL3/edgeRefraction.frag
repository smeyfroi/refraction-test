#version 410 core

in vec2 fragTexCoord;
out vec4 fragColor;

uniform sampler2D backgroundTex;
uniform vec2 rectCenter;
uniform vec2 rectHalfSize;
uniform float rectAngle;
uniform float edgeThicknessNorm;
uniform float refractionStrength;

mat2 rotate2D(float angle) {
  float c = cos(angle);
  float s = sin(angle);
  return mat2(c, -s, s, c);
}

void main() {
  vec2 distortedUV = fragTexCoord;
  
  vec2 toPixel = fragTexCoord - rectCenter;
  mat2 rotation = rotate2D(-rectAngle);
  vec2 localPos = rotation * toPixel;
  
  vec2 absLocal = abs(localPos);
  
  if (absLocal.x <= rectHalfSize.x && absLocal.y <= rectHalfSize.y) {
    float distLeft = rectHalfSize.x - absLocal.x;
    float distTop = rectHalfSize.y - absLocal.y;
    
    float minDist = min(distLeft, distTop);
    
    if (minDist < edgeThicknessNorm) {
      float edgePercent = 1.0 - (minDist / edgeThicknessNorm);
      float falloff = pow(edgePercent, 3.0);
      
      vec2 distortionDirLocal = vec2(0.0);
      
      if (minDist == distLeft) {
        distortionDirLocal = vec2(sign(localPos.x), 0.0);
      } else {
        distortionDirLocal = vec2(0.0, sign(localPos.y));
      }
      
      if (distLeft < edgeThicknessNorm && distTop < edgeThicknessNorm) {
        distortionDirLocal = normalize(vec2(sign(localPos.x), sign(localPos.y)));
        float cornerFalloff = min(distLeft / edgeThicknessNorm, distTop / edgeThicknessNorm);
        falloff = pow(1.0 - cornerFalloff, 3.0);
      }
      
      mat2 invRotation = rotate2D(rectAngle);
      vec2 distortionDir = invRotation * distortionDirLocal;
      
      float distortionAmount = falloff * refractionStrength * edgeThicknessNorm;
      distortedUV = fragTexCoord + distortionDir * distortionAmount;
      distortedUV = clamp(distortedUV, vec2(0.0), vec2(1.0));
    }
  }
  
  fragColor = texture(backgroundTex, distortedUV);
}
