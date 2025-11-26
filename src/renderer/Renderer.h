#ifndef BATTLEZONE_RENDERER_H
#define BATTLEZONE_RENDERER_H

#include <vector>
#include "math/Math.h"

namespace BattleZone {

struct Color {
    float r, g, b;

    Color(float red = 1.0f, float green = 1.0f, float blue = 1.0f)
        : r(red), g(green), b(blue) {}
};

struct Vertex2D {
    float x, y;

    Vertex2D(float px = 0.0f, float py = 0.0f)
        : x(px), y(py) {}
};

class Renderer {
public:
    Renderer();
    ~Renderer();

    void init();
    void init3D(int viewportWidth, int viewportHeight, float fovDegrees = 60.0f);
    void clear();
    void present();

    // 2D drawing (for compatibility)
    void drawLine(float x1, float y1, float x2, float y2, const Color& color);
    void drawWireframeRect(float x, float y, float width, float height, const Color& color);
    void drawWireframePoly(const std::vector<Vertex2D>& vertices, const Color& color);

    // 3D drawing
    void drawLine3D(const Vector3& start, const Vector3& end, const Color& color);
    void drawWireframeCube(const Vector3& center, float size, const Color& color);
    void drawWireframePyramid(const Vector3& center, float size, const Color& color);

    // Matrix operations
    void setProjectionMatrix(const Matrix4& projection);
    void setViewMatrix(const Matrix4& view);
    void setModelMatrix(const Matrix4& model);

    void setLineWidth(float width);

private:
    float m_lineWidth;
    int m_viewportWidth;
    int m_viewportHeight;
    Matrix4 m_projectionMatrix;
    Matrix4 m_viewMatrix;
    Matrix4 m_modelMatrix;

    // Helper to project 3D point to screen space
    Vector3 projectToScreen(const Vector3& point) const;
};

}

#endif // BATTLEZONE_RENDERER_H
