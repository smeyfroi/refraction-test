#pragma once

#include "ofMain.h"
#include <vector>

class ofApp : public ofBaseApp {
public:
    void setup();
    void update();
    void draw();
  void drawRefractionRectangle(const ofRectangle& bounds, float angle, const ofMesh& mesh);

    ofFbo backgroundFbo;
    ofShader edgeRefractionShader;
    
    struct RefractiveRect {
        ofRectangle bounds;
        ofVec2f velocity;
        float angle;
        float angularVelocity;
        ofMesh mesh;
    };
    vector<RefractiveRect> rectangles;
  
  ofMesh createRectMesh(const ofRectangle& bounds);
};
