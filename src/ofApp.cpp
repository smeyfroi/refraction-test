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
    
    // Pass screen size to both vertex and fragment shader
    edgeRefractionShader.setUniform2f("screenSize",
                                      (float)ofGetWidth(),
                                      (float)ofGetHeight());
    
    edgeRefractionShader.setUniform4f("rectBounds",
                                      bounds.x, bounds.y,
                                      bounds.width, bounds.height);
    
    edgeRefractionShader.setUniform1f("edgeThickness", 40.0f);
    edgeRefractionShader.setUniform1f("refractionStrength", 0.8f);
    
    ofSetColor(255, 255, 255, 255);
    
    float margin = 10.0f;
    ofDrawRectangle(bounds.x - margin,
                   bounds.y - margin,
                   bounds.width + margin * 2,
                   bounds.height + margin * 2);
    
    edgeRefractionShader.end();
}

void ofApp::draw() {
  // PASS 1: Render static colored shapes to FBO
  backgroundFbo.begin();
  ofClear(220, 220, 220, 255);  // Light gray background
  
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
  
  // DEBUG: Draw FBO directly first to confirm it has content
  ofSetColor(255);
  backgroundFbo.draw(0, 0);
  
  // Draw text overlay
  ofSetColor(0);
  ofDrawBitmapString("Background FBO drawn - you should see colored shapes", 10, 20);
  
  // Then try shader rectangles
  ofEnableAlphaBlending();
  for (const auto& rect : rectangles) {
      drawRefractionRectangle(rect.bounds);
  }
  ofDisableAlphaBlending();
}
