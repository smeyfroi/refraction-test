#version 410 core

in vec2 fragTexCoord;
in vec2 rectCenter;
in vec2 rectHalfSize;
in float rectAngle;
in vec4 rectColor;

out vec4 fragColor;

uniform sampler2D backgroundTex;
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
  
  float distToEdgeX = abs(absLocal.x - rectHalfSize.x);
  float distToEdgeY = abs(absLocal.y - rectHalfSize.y);
  
  bool insideX = absLocal.x <= rectHalfSize.x;
  bool insideY = absLocal.y <= rectHalfSize.y;
  
  float distToEdge = 999.0;
  vec2 edgeNormal = vec2(0.0);
  
  if (insideX && insideY) {
    float distLeft = rectHalfSize.x - absLocal.x;
    float distTop = rectHalfSize.y - absLocal.y;
    distToEdge = min(distLeft, distTop);
    
    if (distToEdge == distLeft) {
      edgeNormal = vec2(sign(localPos.x), 0.0);
    } else {
      edgeNormal = vec2(0.0, sign(localPos.y));
    }
    
    if (distLeft < edgeThicknessNorm && distTop < edgeThicknessNorm) {
      edgeNormal = normalize(vec2(sign(localPos.x), sign(localPos.y)));
      distToEdge = min(distLeft, distTop);
    }
  } else if (insideX && !insideY) {
    distToEdge = distToEdgeY;
    edgeNormal = vec2(0.0, sign(localPos.y));
  } else if (!insideX && insideY) {
    distToEdge = distToEdgeX;
    edgeNormal = vec2(sign(localPos.x), 0.0);
  } else {
    distToEdge = length(vec2(distToEdgeX, distToEdgeY));
    edgeNormal = normalize(vec2(sign(localPos.x) * distToEdgeX, sign(localPos.y) * distToEdgeY));
  }
  
  if (distToEdge < edgeThicknessNorm) {
    float edgePercent = 1.0 - (distToEdge / edgeThicknessNorm);
    float falloff = pow(edgePercent, 2.0);
    
    mat2 invRotation = rotate2D(rectAngle);
    vec2 distortionDir = invRotation * edgeNormal;
    
    float distortionAmount = falloff * refractionStrength * edgeThicknessNorm;
    distortedUV = fragTexCoord - distortionDir * distortionAmount;
    distortedUV = clamp(distortedUV, vec2(0.0), vec2(1.0));
  }
  
  if (distToEdge >= edgeThicknessNorm && !(insideX && insideY)) {
    discard;
  }
  
  vec4 bgColor = texture(backgroundTex, distortedUV);
  
  if (insideX && insideY) {
    fragColor = mix(bgColor, rectColor, rectColor.a * 0.3);
  } else {
    fragColor = bgColor;
  }
}
