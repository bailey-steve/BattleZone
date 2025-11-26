#include "renderer/Renderer.h"
#include <GL/gl.h>

namespace BattleZone {

Renderer::Renderer()
    : m_lineWidth(2.0f)
    , m_viewportWidth(800)
    , m_viewportHeight(600)
{
}

Renderer::~Renderer() {
}

void Renderer::init() {
    // Set up OpenGL for 2D rendering
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0.0, 800.0, 600.0, 0.0, -1.0, 1.0);  // 800x600 viewport, origin top-left

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    // Enable line smoothing for better wireframe appearance
    glEnable(GL_LINE_SMOOTH);
    glHint(GL_LINE_SMOOTH_HINT, GL_NICEST);

    // Enable blending for smooth lines
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glLineWidth(m_lineWidth);
}

void Renderer::clear() {
    // Clear to black
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void Renderer::present() {
    glFlush();
}

void Renderer::drawLine(float x1, float y1, float x2, float y2, const Color& color) {
    glColor3f(color.r, color.g, color.b);
    glBegin(GL_LINES);
        glVertex2f(x1, y1);
        glVertex2f(x2, y2);
    glEnd();
}

void Renderer::drawWireframeRect(float x, float y, float width, float height, const Color& color) {
    glColor3f(color.r, color.g, color.b);
    glBegin(GL_LINE_LOOP);
        glVertex2f(x, y);
        glVertex2f(x + width, y);
        glVertex2f(x + width, y + height);
        glVertex2f(x, y + height);
    glEnd();
}

void Renderer::drawWireframePoly(const std::vector<Vertex2D>& vertices, const Color& color) {
    if (vertices.size() < 2) return;

    glColor3f(color.r, color.g, color.b);
    glBegin(GL_LINE_LOOP);
    for (const auto& vertex : vertices) {
        glVertex2f(vertex.x, vertex.y);
    }
    glEnd();
}

void Renderer::setLineWidth(float width) {
    m_lineWidth = width;
    glLineWidth(width);
}

void Renderer::init3D(int viewportWidth, int viewportHeight, float fovDegrees) {
    m_viewportWidth = viewportWidth;
    m_viewportHeight = viewportHeight;

    // Set viewport
    glViewport(0, 0, viewportWidth, viewportHeight);

    // Create perspective projection
    float aspect = static_cast<float>(viewportWidth) / static_cast<float>(viewportHeight);
    m_projectionMatrix = Matrix4::perspective(degToRad(fovDegrees), aspect, 0.1f, 100.0f);

    // Set up OpenGL for 3D rendering
    glMatrixMode(GL_PROJECTION);
    glLoadMatrixf(m_projectionMatrix.m.data());

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    // Enable depth testing for 3D
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);

    // Enable line smoothing for better wireframe appearance
    glEnable(GL_LINE_SMOOTH);
    glHint(GL_LINE_SMOOTH_HINT, GL_NICEST);

    // Enable blending for smooth lines
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glLineWidth(m_lineWidth);

    // Initialize view and model matrices
    m_viewMatrix.identity();
    m_modelMatrix.identity();
}

void Renderer::setProjectionMatrix(const Matrix4& projection) {
    m_projectionMatrix = projection;
}

void Renderer::setViewMatrix(const Matrix4& view) {
    m_viewMatrix = view;
    // Model matrix will be set separately before each draw call
}

void Renderer::setModelMatrix(const Matrix4& model) {
    m_modelMatrix = model;

    // Update OpenGL modelview matrix (View * Model)
    glMatrixMode(GL_MODELVIEW);
    Matrix4 modelView = m_viewMatrix * m_modelMatrix;
    glLoadMatrixf(modelView.m.data());
}

Vector3 Renderer::projectToScreen(const Vector3& point) const {
    // This is now unused but kept for compatibility
    return point;
}

void Renderer::drawLine3D(const Vector3& start, const Vector3& end, const Color& color) {
    glColor3f(color.r, color.g, color.b);
    glBegin(GL_LINES);
        glVertex3f(start.x, start.y, start.z);
        glVertex3f(end.x, end.y, end.z);
    glEnd();
}

void Renderer::drawWireframeCube(const Vector3& center, float size, const Color& color) {
    float half = size / 2.0f;

    // Define 8 corners of the cube
    Vector3 corners[8] = {
        Vector3(center.x - half, center.y - half, center.z - half),  // 0: left-bottom-front
        Vector3(center.x + half, center.y - half, center.z - half),  // 1: right-bottom-front
        Vector3(center.x + half, center.y + half, center.z - half),  // 2: right-top-front
        Vector3(center.x - half, center.y + half, center.z - half),  // 3: left-top-front
        Vector3(center.x - half, center.y - half, center.z + half),  // 4: left-bottom-back
        Vector3(center.x + half, center.y - half, center.z + half),  // 5: right-bottom-back
        Vector3(center.x + half, center.y + half, center.z + half),  // 6: right-top-back
        Vector3(center.x - half, center.y + half, center.z + half)   // 7: left-top-back
    };

    // Draw 12 edges
    // Front face
    drawLine3D(corners[0], corners[1], color);
    drawLine3D(corners[1], corners[2], color);
    drawLine3D(corners[2], corners[3], color);
    drawLine3D(corners[3], corners[0], color);

    // Back face
    drawLine3D(corners[4], corners[5], color);
    drawLine3D(corners[5], corners[6], color);
    drawLine3D(corners[6], corners[7], color);
    drawLine3D(corners[7], corners[4], color);

    // Connecting edges
    drawLine3D(corners[0], corners[4], color);
    drawLine3D(corners[1], corners[5], color);
    drawLine3D(corners[2], corners[6], color);
    drawLine3D(corners[3], corners[7], color);
}

void Renderer::drawWireframePyramid(const Vector3& center, float size, const Color& color) {
    float half = size / 2.0f;

    // Define 5 vertices: 4 base corners + 1 apex
    Vector3 base[4] = {
        Vector3(center.x - half, center.y + half, center.z - half),  // bottom-left-front
        Vector3(center.x + half, center.y + half, center.z - half),  // bottom-right-front
        Vector3(center.x + half, center.y + half, center.z + half),  // bottom-right-back
        Vector3(center.x - half, center.y + half, center.z + half)   // bottom-left-back
    };
    Vector3 apex(center.x, center.y - half, center.z);  // top center

    // Draw base
    drawLine3D(base[0], base[1], color);
    drawLine3D(base[1], base[2], color);
    drawLine3D(base[2], base[3], color);
    drawLine3D(base[3], base[0], color);

    // Draw edges to apex
    drawLine3D(base[0], apex, color);
    drawLine3D(base[1], apex, color);
    drawLine3D(base[2], apex, color);
    drawLine3D(base[3], apex, color);
}

}
