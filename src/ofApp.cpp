#include "ofApp.h"
#include <algorithm>
#include <cmath>
#include <chrono>

void ofApp::setup() {
  ofDisableArbTex();

  // Allocate FBO with settings for sampler2D (not sampler2DRect)
//  ofFbo::Settings fboSettings;
//  fboSettings.width = ofGetWidth();
//  fboSettings.height = ofGetHeight();
//  fboSettings.internalformat = GL_RGBA;
//  fboSettings.textureTarget = GL_TEXTURE_2D;  // CRITICAL: Force GL_TEXTURE_2D
//  fboSettings.minFilter = GL_LINEAR;
//  fboSettings.maxFilter = GL_LINEAR;
//  fboSettings.wrapModeHorizontal = GL_CLAMP_TO_EDGE;
//  fboSettings.wrapModeVertical = GL_CLAMP_TO_EDGE;
//  
//  backgroundFbo.allocate(fboSettings);
  backgroundFbo.allocate(ofGetWidth(), ofGetHeight(), GL_RGBA);
  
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
  
  // Initialize moving rectangles with random positions/velocities (normalized 0-1)
  for (int i = 0; i < 5; i++) {
    RefractiveRect rect;
    rect.bounds = ofRectangle(
                              ofRandom(0.1, 0.8),
                              ofRandom(0.1, 0.8),
                              ofRandom(0.1, 0.2),
                              ofRandom(0.08, 0.18)
                              );
    rect.velocity = ofVec2f(ofRandom(-0.002, 0.002), ofRandom(-0.002, 0.002));
    rect.angle = ofRandom(0, 360);
    rect.angularVelocity = ofRandom(-1.5, 1.5);
    rect.mesh = createRectMesh(rect.bounds);
    rectangles.push_back(rect);
  }
}

ofMesh ofApp::createRectMesh(const ofRectangle& bounds) {
  ofMesh mesh;
  mesh.setMode(OF_PRIMITIVE_TRIANGLE_FAN);
  
  float halfRectW = 0.5f;
  float halfRectH = 0.5f;
  
  mesh.addVertex(ofVec3f(-halfRectW, -halfRectH, 0));
  mesh.addVertex(ofVec3f(halfRectW, -halfRectH, 0));
  mesh.addVertex(ofVec3f(halfRectW, halfRectH, 0));
  mesh.addVertex(ofVec3f(-halfRectW, halfRectH, 0));
  
  return mesh;
}

void ofApp::update() {
  for (int i = 0; i < rectangles.size(); i++) {
    rectangles[i].bounds.x += rectangles[i].velocity.x;
    rectangles[i].bounds.y += rectangles[i].velocity.y;
    rectangles[i].angle += rectangles[i].angularVelocity;
    
    if (rectangles[i].bounds.x < -rectangles[i].bounds.width) {
      rectangles[i].bounds.x = 1.0f;
    }
    if (rectangles[i].bounds.x > 1.0f) {
      rectangles[i].bounds.x = -rectangles[i].bounds.width;
    }
    if (rectangles[i].bounds.y < -rectangles[i].bounds.height) {
      rectangles[i].bounds.y = 1.0f;
    }
    if (rectangles[i].bounds.y > 1.0f) {
      rectangles[i].bounds.y = -rectangles[i].bounds.height;
    }
  }
}

void ofApp::drawRefractionRectangle(const ofRectangle& bounds, float angle, const ofMesh& mesh) {
  edgeRefractionShader.begin();
  
  edgeRefractionShader.setUniformTexture("backgroundTex",
                                         backgroundFbo.getTexture(), 0);
  
  float centerX = (bounds.x + bounds.width / 2.0f) * ofGetWidth();
  float centerY = (bounds.y + bounds.height / 2.0f) * ofGetHeight();
  float scaledWidth = bounds.width * ofGetWidth();
  float scaledHeight = bounds.height * ofGetHeight();
  
  edgeRefractionShader.setUniform2f("rectHalfSize", 0.5f, 0.5f);
  edgeRefractionShader.setUniform1f("rectAngle", ofDegToRad(angle));
  edgeRefractionShader.setUniform2f("resolution", ofGetWidth(), ofGetHeight());
  edgeRefractionShader.setUniform2f("rectScale", scaledWidth, scaledHeight);
  
  float edgeThicknessPixels = 40.0f;
  float edgeThicknessNorm = edgeThicknessPixels / scaledWidth;
  edgeRefractionShader.setUniform1f("edgeThicknessNorm", edgeThicknessNorm);
  edgeRefractionShader.setUniform1f("refractionStrength", 0.5f);
  
  ofSetColor(255, 255, 255, 255);
  
  ofPushMatrix();
  ofTranslate(centerX, centerY);
  ofRotateDeg(angle);
  ofScale(scaledWidth, scaledHeight);
  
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
       drawRefractionRectangle(rect.bounds, rect.angle, rect.mesh);
   }
   ofDisableAlphaBlending();
}
