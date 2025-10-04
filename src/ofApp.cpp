#include "ofApp.h"
#include <algorithm>
#include <cmath>
#include <chrono>

void ofApp::setup() {
  ofFbo::Settings fboSettings;
  fboSettings.width = ofGetWidth();
  fboSettings.height = ofGetHeight();
  fboSettings.internalformat = GL_RGBA;
  fboSettings.textureTarget = GL_TEXTURE_2D;
  fboSettings.minFilter = GL_LINEAR;
  fboSettings.maxFilter = GL_LINEAR;
  fboSettings.wrapModeHorizontal = GL_CLAMP_TO_EDGE;
  fboSettings.wrapModeVertical = GL_CLAMP_TO_EDGE;
  
  backgroundFbo.allocate(fboSettings);
  
  backgroundFbo.begin();
  ofClear(0, 0, 0, 255);
  backgroundFbo.end();
  
  edgeRefractionShader.load("shadersGL3/edgeRefraction");
  if (!edgeRefractionShader.isLoaded()) {
      ofLogError() << "Shader failed to load!";
  } else {
      ofLogNotice() << "Shader loaded successfully";
  }
  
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
  
  ofMesh quadMesh;
  quadMesh.setMode(OF_PRIMITIVE_TRIANGLE_FAN);
  quadMesh.addVertex(ofVec3f(-1, -1, 0));
  quadMesh.addVertex(ofVec3f(1, -1, 0));
  quadMesh.addVertex(ofVec3f(1, 1, 0));
  quadMesh.addVertex(ofVec3f(-1, 1, 0));
  
  quadVbo.setMesh(quadMesh, GL_STATIC_DRAW);
  
  instanceData.resize(rectangles.size());
  
  glGenVertexArrays(1, &vao);
  
  glGenBuffers(1, &instanceVboId);
  glBindBuffer(GL_ARRAY_BUFFER, instanceVboId);
  glBufferData(GL_ARRAY_BUFFER, instanceData.size() * sizeof(InstanceData), NULL, GL_DYNAMIC_DRAW);
  glBindBuffer(GL_ARRAY_BUFFER, 0);
  
  updateInstanceData();
}

void ofApp::updateInstanceData() {
  static bool colorsInitialized = false;
  
  for (int i = 0; i < rectangles.size(); i++) {
    instanceData[i].center.x = (rectangles[i].bounds.x + rectangles[i].bounds.width / 2.0f) / (float)ofGetWidth();
    instanceData[i].center.y = (rectangles[i].bounds.y + rectangles[i].bounds.height / 2.0f) / (float)ofGetHeight();
    instanceData[i].halfSize.x = (rectangles[i].bounds.width / 2.0f) / (float)ofGetWidth();
    instanceData[i].halfSize.y = (rectangles[i].bounds.height / 2.0f) / (float)ofGetHeight();
    instanceData[i].angle = ofDegToRad(rectangles[i].angle);
    instanceData[i].padding = 0.0f;
    
    if (!colorsInitialized) {
      instanceData[i].color = ofVec4f(ofRandom(0.5, 1.0), ofRandom(0.5, 1.0), ofRandom(0.5, 1.0), 0.8f);
    }
  }
  
  colorsInitialized = true;
  
  glBindBuffer(GL_ARRAY_BUFFER, instanceVboId);
  glBufferData(GL_ARRAY_BUFFER, instanceData.size() * sizeof(InstanceData), instanceData.data(), GL_DYNAMIC_DRAW);
  glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void ofApp::update() {
  for (int i = 0; i < rectangles.size(); i++) {
    rectangles[i].bounds.x += rectangles[i].velocity.x;
    rectangles[i].bounds.y += rectangles[i].velocity.y;
    rectangles[i].angle += rectangles[i].angularVelocity;
    
    float centerX = rectangles[i].bounds.x + rectangles[i].bounds.width / 2.0f;
    float centerY = rectangles[i].bounds.y + rectangles[i].bounds.height / 2.0f;
    float maxDim = max(rectangles[i].bounds.width, rectangles[i].bounds.height);
    
    if (centerX < -maxDim) {
      rectangles[i].bounds.x = ofGetWidth() + maxDim - rectangles[i].bounds.width / 2.0f;
    }
    if (centerX > ofGetWidth() + maxDim) {
      rectangles[i].bounds.x = -maxDim - rectangles[i].bounds.width / 2.0f;
    }
    if (centerY < -maxDim) {
      rectangles[i].bounds.y = ofGetHeight() + maxDim - rectangles[i].bounds.height / 2.0f;
    }
    if (centerY > ofGetHeight() + maxDim) {
      rectangles[i].bounds.y = -maxDim - rectangles[i].bounds.height / 2.0f;
    }
  }
  updateInstanceData();
}

void ofApp::drawRefractionRectangles() {
  if (rectangles.empty()) return;
  
  edgeRefractionShader.begin();
  edgeRefractionShader.setUniformTexture("backgroundTex", backgroundFbo.getTexture(), 0);
  
  float edgeThicknessPixels = 30.0f;
  float normThickness = edgeThicknessPixels / (float)ofGetWidth();
  edgeRefractionShader.setUniform1f("edgeThicknessNorm", normThickness);
  edgeRefractionShader.setUniform1f("refractionStrength", 0.5f);
  edgeRefractionShader.setUniform2f("resolution", ofGetWidth(), ofGetHeight());
  
  ofSetColor(255, 255, 255, 255);
  
  int posLoc = edgeRefractionShader.getAttributeLocation("position");
  int centerLoc = edgeRefractionShader.getAttributeLocation("instanceCenter");
  int halfSizeLoc = edgeRefractionShader.getAttributeLocation("instanceHalfSize");
  int angleLoc = edgeRefractionShader.getAttributeLocation("instanceAngle");
  int colorLoc = edgeRefractionShader.getAttributeLocation("instanceColor");
  
  GLuint quadVboId = quadVbo.getVertId();
  
  glBindVertexArray(vao);
  
  glBindBuffer(GL_ARRAY_BUFFER, quadVboId);
  glEnableVertexAttribArray(posLoc);
  glVertexAttribPointer(posLoc, 3, GL_FLOAT, GL_FALSE, 0, 0);
  
  glBindBuffer(GL_ARRAY_BUFFER, instanceVboId);
  
  glEnableVertexAttribArray(centerLoc);
  glVertexAttribPointer(centerLoc, 2, GL_FLOAT, GL_FALSE, sizeof(InstanceData), (void*)0);
  glVertexAttribDivisor(centerLoc, 1);
  
  glEnableVertexAttribArray(halfSizeLoc);
  glVertexAttribPointer(halfSizeLoc, 2, GL_FLOAT, GL_FALSE, sizeof(InstanceData), (void*)sizeof(ofVec2f));
  glVertexAttribDivisor(halfSizeLoc, 1);
  
  glEnableVertexAttribArray(angleLoc);
  glVertexAttribPointer(angleLoc, 1, GL_FLOAT, GL_FALSE, sizeof(InstanceData), (void*)(sizeof(ofVec2f) * 2));
  glVertexAttribDivisor(angleLoc, 1);
  
  glEnableVertexAttribArray(colorLoc);
  glVertexAttribPointer(colorLoc, 4, GL_FLOAT, GL_FALSE, sizeof(InstanceData), (void*)(sizeof(ofVec2f) * 2 + sizeof(float) * 2));
  glVertexAttribDivisor(colorLoc, 1);
  
  glDrawArraysInstanced(GL_TRIANGLE_FAN, 0, 4, rectangles.size());
  
  glVertexAttribDivisor(centerLoc, 0);
  glVertexAttribDivisor(halfSizeLoc, 0);
  glVertexAttribDivisor(angleLoc, 0);
  glVertexAttribDivisor(colorLoc, 0);
  
  glBindVertexArray(0);
  glBindBuffer(GL_ARRAY_BUFFER, 0);
  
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
   glEnable(GL_BLEND);
   glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
   glDisable(GL_DEPTH_TEST);
   drawRefractionRectangles();
   glEnable(GL_DEPTH_TEST);
   ofDisableAlphaBlending();
}
