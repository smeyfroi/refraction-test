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
    rectangles.push_back(rect);
  }
}

void ofApp::update() {
  for (int i = 0; i < rectangles.size(); i++) {
    // Update position
    rectangles[i].bounds.x += rectangles[i].velocity.x;
    rectangles[i].bounds.y += rectangles[i].velocity.y;
    
    // Wrap around screen edges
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

void ofApp::drawRefractionRectangle(const ofRectangle& bounds) {
  edgeRefractionShader.begin();
  
  edgeRefractionShader.setUniformTexture("backgroundTex",
                                         backgroundFbo.getTexture(), 0);
  
  // Convert bounds to normalized coordinates once in C++
  float normX = bounds.x / (float)ofGetWidth();
  float normY = bounds.y / (float)ofGetHeight();
  float normW = bounds.width / (float)ofGetWidth();
  float normH = bounds.height / (float)ofGetHeight();
  
  edgeRefractionShader.setUniform4f("rectBoundsNorm", normX, normY, normW, normH);
  
  // Convert edge thickness to normalized space (use average for simplicity)
  float edgeThicknessPixels = 40.0f;
  float normThickness = edgeThicknessPixels / (float)ofGetWidth();
  edgeRefractionShader.setUniform1f("edgeThicknessNorm", normThickness);
  
  edgeRefractionShader.setUniform1f("refractionStrength", 0.8f);
  
  ofSetColor(255, 255, 255, 255);
  
  // Create mesh with explicit texture coordinates
  float margin = 10.0f;
  float x1 = bounds.x - margin;
  float y1 = bounds.y - margin;
  float x2 = bounds.x + bounds.width + margin;
  float y2 = bounds.y + bounds.height + margin;
  
  ofMesh mesh;
  mesh.setMode(OF_PRIMITIVE_TRIANGLE_FAN);
  
  // Vertices in screen space
  mesh.addVertex(ofVec3f(x1, y1, 0));
  mesh.addVertex(ofVec3f(x2, y1, 0));
  mesh.addVertex(ofVec3f(x2, y2, 0));
  mesh.addVertex(ofVec3f(x1, y2, 0));
  
  // Texture coordinates normalized to screen space
  mesh.addTexCoord(ofVec2f(x1 / (float)ofGetWidth(), y1 / (float)ofGetHeight()));
  mesh.addTexCoord(ofVec2f(x2 / (float)ofGetWidth(), y1 / (float)ofGetHeight()));
  mesh.addTexCoord(ofVec2f(x2 / (float)ofGetWidth(), y2 / (float)ofGetHeight()));
  mesh.addTexCoord(ofVec2f(x1 / (float)ofGetWidth(), y2 / (float)ofGetHeight()));
  
  mesh.draw();
  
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
   
   // Draw rectangles with shader
   ofEnableAlphaBlending();
   for (const auto& rect : rectangles) {
       drawRefractionRectangle(rect.bounds);
   }
   ofDisableAlphaBlending();
}
