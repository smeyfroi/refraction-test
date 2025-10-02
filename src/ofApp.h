#pragma once

#include "ofMain.h"
#include <vector>

class ofApp : public ofBaseApp {
public:
    void setup();
    void update();
    void draw();
  void drawRefractionRectangle(const ofRectangle& bounds);

    ofFbo backgroundFbo;
    ofShader edgeRefractionShader;
    
    // Rectangle data structures
    struct RefractiveRect {
        ofRectangle bounds;
        ofVec2f velocity;
    };
    vector<RefractiveRect> rectangles;
};
