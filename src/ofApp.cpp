#include "ofApp.h"
#include <algorithm>
#include <cmath>
#include <chrono>

void ofApp::setup() {
  ofDisableArbTex();
  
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
    rectangles.push_back(rect);
  }
  
  quadMesh = createQuadMesh();
}

ofMesh ofApp::createQuadMesh() {
  ofMesh mesh;
  mesh.setMode(OF_PRIMITIVE_TRIANGLE_STRIP);
  mesh.addVertex(glm::vec3(-0.5, -0.5, 0.0));
  mesh.addVertex(glm::vec3(0.5, -0.5, 0.0));
  mesh.addVertex(glm::vec3(-0.5, 0.5, 0.0));
  mesh.addVertex(glm::vec3(0.5, 0.5, 0.0));
  mesh.addTexCoord(glm::vec2(0.0, 0.0));
  mesh.addTexCoord(glm::vec2(1.0, 0.0));
  mesh.addTexCoord(glm::vec2(0.0, 1.0));
  mesh.addTexCoord(glm::vec2(1.0, 1.0));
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

void ofApp::drawRefractionRectangle(const ofRectangle& bounds, float angle) {
  float centerX = bounds.x + bounds.width / 2.0f;
  float centerY = bounds.y + bounds.height / 2.0f;
  
  edgeRefractionShader.begin();
  edgeRefractionShader.setUniformTexture("backgroundTex", backgroundFbo.getTexture(), 0);
  edgeRefractionShader.setUniform1f("rectAngle", ofDegToRad(angle));
  edgeRefractionShader.setUniform2f("rectCenter", centerX, centerY);
  edgeRefractionShader.setUniform2f("rectSize", bounds.width, bounds.height);
  edgeRefractionShader.setUniform1f("edgeThicknessNorm", 0.15f);
  edgeRefractionShader.setUniform1f("refractionStrength", 0.06f);
  
  edgeRefractionShader.setUniform1f("reflectionStrength", 0.8f);
  edgeRefractionShader.setUniform1f("reflectionFalloff", 1.2f);
  edgeRefractionShader.setUniform1f("reflectionOffset", 0.05f);
  
  edgeRefractionShader.setUniform1f("fresnelStrength", 0.15f);
  edgeRefractionShader.setUniform1f("fresnelFalloff", 6.0f);
  
  ofPushMatrix();
  ofTranslate(centerX, centerY);
  ofRotateDeg(angle);
  ofScale(bounds.width, bounds.height);
  
  quadMesh.draw();
  
  ofPopMatrix();
  edgeRefractionShader.end();
}

void ofApp::draw() {
  backgroundFbo.begin();
  ofClear(128, 128, 128, 255);
  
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
  
  ofPushMatrix();
  ofScale(ofGetWidth(), ofGetHeight());
  for (const auto& rect : rectangles) {
    drawRefractionRectangle(rect.bounds, rect.angle);
  }
  ofPopMatrix();
}
