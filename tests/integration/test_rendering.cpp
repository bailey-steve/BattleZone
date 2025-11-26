#include <iostream>
#include <SDL2/SDL.h>
#include <GL/gl.h>
#include "../../src/core/Window.h"
#include "../../src/renderer/Renderer.h"

using namespace BattleZone;

bool testWindowCreation() {
    std::cout << "Test 1: Window creation..." << std::flush;

    Window window("Test Window", 800, 600);
    bool result = window.init();

    if (result) {
        std::cout << " PASSED" << std::endl;
    } else {
        std::cout << " FAILED" << std::endl;
    }

    return result;
}

bool testOpenGLContext() {
    std::cout << "Test 2: OpenGL context initialization..." << std::flush;

    Window window("Test Window", 800, 600);
    if (!window.init()) {
        std::cout << " FAILED (window init)" << std::endl;
        return false;
    }

    const GLubyte* version = glGetString(GL_VERSION);
    bool result = (version != nullptr);

    if (result) {
        std::cout << " PASSED (OpenGL " << version << ")" << std::endl;
    } else {
        std::cout << " FAILED" << std::endl;
    }

    return result;
}

bool testDrawCalls() {
    std::cout << "Test 3: Draw calls execute without errors..." << std::flush;

    Window window("Test Window", 800, 600);
    if (!window.init()) {
        std::cout << " FAILED (window init)" << std::endl;
        return false;
    }

    Renderer renderer;
    renderer.init();

    // Clear any previous errors
    while(glGetError() != GL_NO_ERROR);

    // Perform draw operations
    renderer.clear();
    renderer.drawLine(100, 100, 200, 200, Color(1.0f, 0.0f, 0.0f));
    renderer.drawWireframeRect(300, 300, 100, 100, Color(0.0f, 1.0f, 0.0f));
    renderer.present();

    // Check for OpenGL errors
    GLenum error = glGetError();
    bool result = (error == GL_NO_ERROR);

    if (result) {
        std::cout << " PASSED" << std::endl;
    } else {
        std::cout << " FAILED (GL Error: " << error << ")" << std::endl;
    }

    return result;
}

bool testFrameLoop() {
    std::cout << "Test 4: Window runs for 100 frames..." << std::flush;

    Window window("Test Window", 800, 600);
    if (!window.init()) {
        std::cout << " FAILED (window init)" << std::endl;
        return false;
    }

    Renderer renderer;
    renderer.init();

    const int TARGET_FRAMES = 100;
    int frameCount = 0;

    Uint32 startTime = SDL_GetTicks();

    while (frameCount < TARGET_FRAMES) {
        // Handle events (to prevent window from hanging)
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                break;
            }
        }

        // Render
        renderer.clear();
        renderer.drawWireframeRect(350, 250, 100, 100, Color(0.0f, 1.0f, 0.0f));
        renderer.present();
        window.swapBuffers();

        frameCount++;

        // Small delay to prevent maxing out CPU
        SDL_Delay(1);
    }

    Uint32 endTime = SDL_GetTicks();
    Uint32 elapsed = endTime - startTime;

    bool result = (frameCount == TARGET_FRAMES);

    if (result) {
        std::cout << " PASSED (" << frameCount << " frames in " << elapsed << "ms)" << std::endl;
    } else {
        std::cout << " FAILED (only " << frameCount << " frames)" << std::endl;
    }

    return result;
}

int main() {
    std::cout << "========================================" << std::endl;
    std::cout << "BattleZone Milestone 1 Integration Tests" << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << std::endl;

    int passedTests = 0;
    int totalTests = 4;

    if (testWindowCreation()) passedTests++;
    if (testOpenGLContext()) passedTests++;
    if (testDrawCalls()) passedTests++;
    if (testFrameLoop()) passedTests++;

    std::cout << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << "Results: " << passedTests << "/" << totalTests << " tests passed" << std::endl;
    std::cout << "========================================" << std::endl;

    return (passedTests == totalTests) ? 0 : 1;
}
