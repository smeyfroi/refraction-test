# Agent Guidelines for refraction-test

## Build Commands
- **Build (Debug)**: `make Debug` or open Xcode project and build
- **Build (Release)**: `make Release` 
- **Clean**: `make clean`
- **Run**: Execute `bin/refraction-test` after building, or run from Xcode

## Framework
- openFrameworks C++ creative coding framework
- Uses GL 4.1 shaders (GL3/GLSL 410)
- Xcode project available for macOS development

## Code Style
- **Imports**: Use `#include "ofMain.h"` for openFrameworks, standard library with angle brackets (`<vector>`, `<algorithm>`)
- **Formatting**: 2-space indentation, opening braces on same line
- **Types**: Use openFrameworks types (`ofRectangle`, `ofVec2f`, `ofFbo`, `ofShader`), standard containers (`vector`, not `std::vector` in headers)
- **Naming**: camelCase for methods/variables, PascalCase for classes/structs
- **Error Handling**: Use `ofLogError()`, `ofLogNotice()` for logging, check `.isLoaded()` for resources
- **Shaders**: Store in `data/shadersGL3/` directory, load with `.load("shadersGL3/name")` (no extension)
- **FBO Settings**: Use `GL_TEXTURE_2D` for sampler2D compatibility, not `GL_TEXTURE_RECTANGLE`
- **Uniforms**: Normalize coordinates when passing to shaders for resolution independence
