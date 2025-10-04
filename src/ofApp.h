#pragma once

#include "ofMain.h"
#include <vector>

class ofApp : public ofBaseApp {
public:
    void setup();
    void update();
    void draw();
  void drawRefractionRectangles();
  void updateInstanceData();

    ofFbo backgroundFbo;
    ofShader edgeRefractionShader;
    GLuint instanceVboId;
    ofVbo quadVbo;
    GLuint vao;
    
    struct RefractiveRect {
        ofRectangle bounds;
        ofVec2f velocity;
        float angle;
        float angularVelocity;
    };
    vector<RefractiveRect> rectangles;
    
    struct InstanceData {
        ofVec2f center;
        ofVec2f halfSize;
        float angle;
        float padding;
        ofVec4f color;
    };
    vector<InstanceData> instanceData;
};
