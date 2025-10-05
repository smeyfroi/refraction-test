#pragma once

#include "ofMain.h"
#include <vector>

class ofApp : public ofBaseApp {
public:
  void setup();
  void update();
  void draw();
  void drawRefractionRectangle(const ofRectangle& bounds, float angle);
  ofMesh createQuadMesh();
  ofMesh quadMesh;

  ofFbo backgroundFbo;
  ofShader edgeRefractionShader;
  
  struct RefractiveRect {
    ofRectangle bounds;
    ofVec2f velocity;
    float angle;
    float angularVelocity;
  };
  vector<RefractiveRect> rectangles;
};
