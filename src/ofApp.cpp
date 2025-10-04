#include "ofApp.h"
#include <algorithm>
#include <cmath>
#include <chrono>

void ofApp::setup() {
  // Allocate FBO with settings for sampler2D (not sampler2DRect)
  ofFbo::Settings fboSettings;
  fboSettings.width = ofGetWidth();
  fboSettings.height = ofGetHeight();
  fboSettings.internalformat = GL_RGBA;
  fboSettings.textureTarget = GL_TEXTURE_2D;  // CRITICAL: Force GL_TEXTURE_2D
  fboSettings.minFilter = GL_LINEAR;
  fboSettings.maxFilter = GL_LINEAR;
  fboSettings.wrapModeHorizontal = GL_CLAMP_TO_EDGE;
  fboSettings.wrapModeVertical = GL_CLAMP_TO_EDGE;
  
  backgroundFbo.allocate(fboSettings);
  
  backgroundFbo.begin();
  ofClear(0, 0, 0, 255);
  backgroundFbo.end();
  
  edgeRefractionShader.load("shadersGL3/edgeRefraction");
  // Check for shader errors
  if (!edgeRefractionShader.isLoaded()) {
      ofLogError() << "Shader failed to load!";
  } else {
      ofLogNotice() << "Shader loaded successfully";
  }
  
  // Initialize moving rectangles with random positions/velocities
  for (int i = 0; i < 5; i++) {
    RefractiveRect rect;
    rect.bounds = ofRectangle(
                              ofRandom(100, ofGetWidth() - 200),
                              ofRandom(100, ofGetHeight() - 200),
                              ofRandom(100, 200),
                              ofRandom(80, 180)
                              );
    rect.velocity = ofVec2f(ofRandom(-2, 2), ofRandom(-2, 2));
    rect.angle = ofRandom(0, 360);
    rect.angularVelocity = ofRandom(-1.5, 1.5);
    rectangles.push_back(rect);
  }
}

void ofApp::update() {
  for (int i = 0; i < rectangles.size(); i++) {
    rectangles[i].bounds.x += rectangles[i].velocity.x;
    rectangles[i].bounds.y += rectangles[i].velocity.y;
    rectangles[i].angle += rectangles[i].angularVelocity;
    
    if (rectangles[i].bounds.x < -rectangles[i].bounds.width) {
      rectangles[i].bounds.x = ofGetWidth();
    }
    if (rectangles[i].bounds.x > ofGetWidth()) {
      rectangles[i].bounds.x = -rectangles[i].bounds.width;
    }
    if (rectangles[i].bounds.y < -rectangles[i].bounds.height) {
      rectangles[i].bounds.y = ofGetHeight();
    }
    if (rectangles[i].bounds.y > ofGetHeight()) {
      rectangles[i].bounds.y = -rectangles[i].bounds.height;
    }
  }
}

void ofApp::drawRefractionRectangle(const ofRectangle& bounds, float angle) {
  edgeRefractionShader.begin();
  
  edgeRefractionShader.setUniformTexture("backgroundTex",
                                         backgroundFbo.getTexture(), 0);
  
  float centerX = bounds.x + bounds.width / 2.0f;
  float centerY = bounds.y + bounds.height / 2.0f;
  float normCenterX = centerX / (float)ofGetWidth();
  float normCenterY = centerY / (float)ofGetHeight();
  float normHalfW = (bounds.width / 2.0f) / (float)ofGetWidth();
  float normHalfH = (bounds.height / 2.0f) / (float)ofGetHeight();
  
  edgeRefractionShader.setUniform2f("rectCenter", normCenterX, normCenterY);
  edgeRefractionShader.setUniform2f("rectHalfSize", normHalfW, normHalfH);
  edgeRefractionShader.setUniform1f("rectAngle", ofDegToRad(angle));
  
  float edgeThicknessPixels = 40.0f;
  float normThickness = edgeThicknessPixels / (float)ofGetWidth();
  edgeRefractionShader.setUniform1f("edgeThicknessNorm", normThickness);
  edgeRefractionShader.setUniform1f("refractionStrength", 0.8f);
  
  ofSetColor(255, 255, 255, 255);
  
  float margin = 60.0f;
  float halfW = bounds.width / 2.0f + margin;
  float halfH = bounds.height / 2.0f + margin;
  float diagonal = sqrt(halfW * halfW + halfH * halfH);
  
  ofPushMatrix();
  ofTranslate(centerX, centerY);
  ofRotateDeg(angle);
  
  ofMesh mesh;
  mesh.setMode(OF_PRIMITIVE_TRIANGLE_FAN);
  
  mesh.addVertex(ofVec3f(-diagonal, -diagonal, 0));
  mesh.addVertex(ofVec3f(diagonal, -diagonal, 0));
  mesh.addVertex(ofVec3f(diagonal, diagonal, 0));
  mesh.addVertex(ofVec3f(-diagonal, diagonal, 0));
  
  float angleRad = ofDegToRad(angle);
  float cosA = cos(angleRad);
  float sinA = sin(angleRad);
  
  for (int i = 0; i < 4; i++) {
    ofVec3f v = mesh.getVertex(i);
    float worldX = centerX + v.x * cosA - v.y * sinA;
    float worldY = centerY + v.x * sinA + v.y * cosA;
    mesh.addTexCoord(ofVec2f(worldX / (float)ofGetWidth(), worldY / (float)ofGetHeight()));
  }
  
  mesh.draw();
  
  ofPopMatrix();
  edgeRefractionShader.end();
}

void ofApp::draw() {
  // PASS 1: Render static colored shapes to FBO
  backgroundFbo.begin();
  ofClear(220, 220, 220, 255);  // Light gray background
  
  // Draw a grid
  ofSetColor(200, 200, 200);
  for (int x = 0; x < ofGetWidth(); x += 50) {
    ofDrawLine(x, 0, x, ofGetHeight());
  }
  for (int y = 0; y < ofGetHeight(); y += 50) {
    ofDrawLine(0, y, ofGetWidth(), y);
  }
  // Draw diagonal grid
  ofSetColor(180, 180, 180);
  for (int i = -ofGetHeight(); i < ofGetWidth(); i += 50) {
    ofDrawLine(i, 0, i + ofGetHeight(), ofGetHeight());
  }
  for (int i = 0; i < ofGetWidth() + ofGetHeight(); i += 50) {
    ofDrawLine(i, 0, i - ofGetHeight(), ofGetHeight());
  }
  
  // Draw various colored shapes
  ofSetColor(255, 100, 100);
  ofDrawRectangle(100, 100, 200, 200);
  
  ofSetColor(100, 255, 100);
  ofDrawRectangle(400, 200, 150, 300);
  
  ofSetColor(100, 100, 255);
  ofDrawCircle(600, 400, 80);
  
  ofSetColor(255, 255, 100);
  ofDrawTriangle(200, 500, 300, 500, 250, 600);
  
  backgroundFbo.end();
  
   ofSetColor(255, 255, 255);
   backgroundFbo.draw(0, 0);
   
   ofEnableAlphaBlending();
   for (const auto& rect : rectangles) {
       drawRefractionRectangle(rect.bounds, rect.angle);
   }
   ofDisableAlphaBlending();
}
