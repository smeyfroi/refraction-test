#version 410 core

in vec2 fragTexCoord;
in vec2 localPos;
out vec4 fragColor;

uniform sampler2D backgroundTex;
uniform float edgeThicknessNorm;
uniform float refractionStrength;
uniform float rectAngle;
uniform vec2 rectSize;
uniform vec2 rectCenter;
uniform float reflectionStrength;
uniform float reflectionFalloff;
uniform float reflectionOffset;
uniform float fresnelStrength;
uniform float fresnelFalloff;

void main() {
  vec2 absLocal = abs(localPos);
  const float rectHalfSize = 0.5;
  
  if (absLocal.x > rectHalfSize || absLocal.y > rectHalfSize) {
    discard;
  }
  
  vec2 sampleUV = fragTexCoord;
  
  if (absLocal.x <= rectHalfSize && absLocal.y <= rectHalfSize) {
    float distLeft = rectHalfSize - absLocal.x;
    float distTop = rectHalfSize - absLocal.y;
    
    float minDist = min(distLeft, distTop);
    
    if (minDist < edgeThicknessNorm) {
      float edgePercent = 1.0 - (minDist / edgeThicknessNorm);
      float falloff = pow(edgePercent, 3.0);
      
      vec2 normalLocal = vec2(0.0);
      
      if (minDist == distLeft) {
        normalLocal = vec2(sign(localPos.x), 0.0);
      } else {
        normalLocal = vec2(0.0, sign(localPos.y));
      }
      
      if (distLeft < edgeThicknessNorm && distTop < edgeThicknessNorm) {
        normalLocal = normalize(vec2(sign(localPos.x), sign(localPos.y)));
        float cornerFalloff = min(distLeft / edgeThicknessNorm, distTop / edgeThicknessNorm);
        falloff = pow(1.0 - cornerFalloff, 3.0);
      }
      
      float distortionAmount = falloff * refractionStrength;
      vec2 distortionUV = normalLocal * distortionAmount;
      
      sampleUV = fragTexCoord + distortionUV;
      sampleUV = clamp(sampleUV, vec2(0.0), vec2(1.0));
    }
  }
  
  vec4 backgroundColor = texture(backgroundTex, sampleUV);
  
  vec2 centerDist = abs(localPos) / rectHalfSize;
  float distFromCenter = length(centerDist);
  
  float reflectionMask = (1.0 - distFromCenter) * reflectionStrength;
  reflectionMask = pow(reflectionMask, reflectionFalloff);
  reflectionMask = clamp(reflectionMask, 0.0, 1.0);
  
  if (reflectionMask > 0.01 && length(localPos) > 0.01) {
    vec2 reflectOffset = normalize(localPos) * reflectionOffset;
    vec2 reflectUV = fragTexCoord - reflectOffset;
    
    if (reflectUV.x >= 0.0 && reflectUV.x <= 1.0 && reflectUV.y >= 0.0 && reflectUV.y <= 1.0) {
      vec4 reflection = texture(backgroundTex, reflectUV);
      backgroundColor.rgb = mix(backgroundColor.rgb, reflection.rgb, reflectionMask);
    }
  }
  
  float edgeOnly = min(absLocal.x, absLocal.y) / rectHalfSize;
  edgeOnly = 1.0 - edgeOnly;
  float edgeBrightness = pow(distFromCenter, fresnelFalloff) * fresnelStrength * edgeOnly;
  backgroundColor.rgb += vec3(edgeBrightness);
  
  fragColor = backgroundColor;
}
