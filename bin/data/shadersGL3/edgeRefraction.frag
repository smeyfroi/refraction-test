#version 410 core

in vec2 fragTexCoord;
in vec2 localPos;
out vec4 fragColor;

uniform sampler2D backgroundTex;
uniform vec2 rectHalfSize;
uniform float edgeThicknessNorm;
uniform float refractionStrength;
uniform vec2 resolution;
uniform float rectAngle;
uniform vec2 rectScale;

mat2 rotate2D(float angle) {
  float c = cos(angle);
  float s = sin(angle);
  return mat2(c, -s, s, c);
}

void main() {
  vec2 distortedUV = fragTexCoord;
  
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
      
      mat2 rotation = rotate2D(rectAngle);
      vec2 distortionWorld = rotation * distortionDirLocal;
      
      float distortionNorm = falloff * refractionStrength * edgeThicknessNorm;
      vec2 distortionPixels = distortionWorld * distortionNorm * rectScale;
      vec2 distortionScreen = distortionPixels / resolution;
      
      distortedUV = fragTexCoord + distortionScreen;
      distortedUV = clamp(distortedUV, vec2(0.0), vec2(1.0));
    }
  }
  
  vec4 backgroundColor = texture(backgroundTex, distortedUV);
  vec4 redOverlay = vec4(1.0, 0.0, 0.0, 0.3);
  fragColor = mix(backgroundColor, redOverlay, redOverlay.a);
}
