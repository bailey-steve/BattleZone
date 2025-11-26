#include <iostream>
#include <SDL2/SDL.h>
#include <GL/gl.h>
#include "../../src/core/Window.h"
#include "../../src/core/Camera.h"
#include "../../src/renderer/Renderer.h"
#include "../../src/math/Math.h"

using namespace BattleZone;

bool testCameraCreation() {
    std::cout << "Test 1: Camera creation..." << std::flush;

    Camera camera(Vector3(0.0f, 0.0f, 5.0f), Vector3(0.0f, 0.0f, 0.0f));
    Matrix4 viewMatrix = camera.getViewMatrix();

    std::cout << " PASSED" << std::endl;
    return true;
}

bool testMathOperations() {
    std::cout << "Test 2: Math operations (Vector3, Matrix4)..." << std::flush;

    Vector3 v1(1.0f, 2.0f, 3.0f);
    Vector3 v2(4.0f, 5.0f, 6.0f);
    Vector3 v3 = v1 + v2;

    if (v3.x != 5.0f || v3.y != 7.0f || v3.z != 9.0f) {
        std::cout << " FAILED (vector addition)" << std::endl;
        return false;
    }

    Matrix4 identity;
    Vector3 transformed = identity.transformPoint(v1);
    if (transformed.x != v1.x || transformed.y != v1.y || transformed.z != v1.z) {
        std::cout << " FAILED (matrix transform)" << std::endl;
        return false;
    }

    std::cout << " PASSED" << std::endl;
    return true;
}

bool test3DInit() {
    std::cout << "Test 3: 3D renderer initialization..." << std::flush;

    Window window("Test Window", 800, 600);
    if (!window.init()) {
        std::cout << " FAILED (window init)" << std::endl;
        return false;
    }

    Renderer renderer;
    renderer.init3D(800, 600, 60.0f);

    // Check if depth test is enabled
    GLboolean depthTest = glIsEnabled(GL_DEPTH_TEST);
    if (!depthTest) {
        std::cout << " FAILED (depth test not enabled)" << std::endl;
        return false;
    }

    std::cout << " PASSED" << std::endl;
    return true;
}

bool test3DDrawCalls() {
    std::cout << "Test 4: 3D draw calls execute without errors..." << std::flush;

    Window window("Test Window", 800, 600);
    if (!window.init()) {
        std::cout << " FAILED (window init)" << std::endl;
        return false;
    }

    Renderer renderer;
    renderer.init3D(800, 600, 60.0f);

    Camera camera(Vector3(0.0f, 2.0f, 10.0f), Vector3(0.0f, 0.0f, 0.0f));
    renderer.setViewMatrix(camera.getViewMatrix());

    // Clear any previous errors
    while(glGetError() != GL_NO_ERROR);

    // Perform 3D draw operations
    renderer.clear();
    renderer.setModelMatrix(Matrix4());
    renderer.drawWireframeCube(Vector3(0.0f, 0.0f, 0.0f), 2.0f, Color(0.0f, 1.0f, 0.0f));
    renderer.drawWireframePyramid(Vector3(3.0f, 0.0f, 0.0f), 2.0f, Color(1.0f, 0.0f, 0.0f));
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

bool test3DFrameLoop() {
    std::cout << "Test 5: 3D rendering runs for 100 frames..." << std::flush;

    Window window("Test Window", 800, 600);
    if (!window.init()) {
        std::cout << " FAILED (window init)" << std::endl;
        return false;
    }

    Renderer renderer;
    renderer.init3D(800, 600, 60.0f);

    Camera camera(Vector3(0.0f, 2.0f, 10.0f), Vector3(0.0f, 0.0f, 0.0f));

    const int TARGET_FRAMES = 100;
    int frameCount = 0;
    float rotation = 0.0f;

    Uint32 startTime = SDL_GetTicks();

    while (frameCount < TARGET_FRAMES) {
        // Handle events
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                break;
            }
        }

        // Update
        rotation += 0.02f;

        // Render
        renderer.clear();
        renderer.setViewMatrix(camera.getViewMatrix());
        renderer.setModelMatrix(Matrix4::rotateY(rotation));
        renderer.drawWireframeCube(Vector3(0.0f, 0.0f, 0.0f), 2.0f, Color(0.0f, 1.0f, 0.0f));
        renderer.present();
        window.swapBuffers();

        frameCount++;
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
    std::cout << "BattleZone Milestone 2: 3D Rendering Tests" << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << std::endl;

    int passedTests = 0;
    int totalTests = 5;

    if (testCameraCreation()) passedTests++;
    if (testMathOperations()) passedTests++;
    if (test3DInit()) passedTests++;
    if (test3DDrawCalls()) passedTests++;
    if (test3DFrameLoop()) passedTests++;

    std::cout << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << "Results: " << passedTests << "/" << totalTests << " tests passed" << std::endl;
    std::cout << "========================================" << std::endl;

    return (passedTests == totalTests) ? 0 : 1;
}
