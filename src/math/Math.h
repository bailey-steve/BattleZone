#ifndef BATTLEZONE_MATH_H
#define BATTLEZONE_MATH_H

#include <cmath>
#include <array>

namespace BattleZone {

struct Vector3 {
    float x, y, z;

    Vector3(float px = 0.0f, float py = 0.0f, float pz = 0.0f)
        : x(px), y(py), z(pz) {}

    Vector3 operator+(const Vector3& other) const {
        return Vector3(x + other.x, y + other.y, z + other.z);
    }

    Vector3 operator-(const Vector3& other) const {
        return Vector3(x - other.x, y - other.y, z - other.z);
    }

    Vector3 operator*(float scalar) const {
        return Vector3(x * scalar, y * scalar, z * scalar);
    }

    float dot(const Vector3& other) const {
        return x * other.x + y * other.y + z * other.z;
    }

    Vector3 cross(const Vector3& other) const {
        return Vector3(
            y * other.z - z * other.y,
            z * other.x - x * other.z,
            x * other.y - y * other.x
        );
    }

    float length() const {
        return std::sqrt(x * x + y * y + z * z);
    }

    Vector3 normalized() const {
        float len = length();
        if (len > 0.0f) {
            return *this * (1.0f / len);
        }
        return *this;
    }
};

// 4x4 Matrix stored in column-major order (OpenGL convention)
struct Matrix4 {
    std::array<float, 16> m;

    Matrix4() {
        identity();
    }

    void identity() {
        m = {
            1, 0, 0, 0,
            0, 1, 0, 0,
            0, 0, 1, 0,
            0, 0, 0, 1
        };
    }

    // Matrix multiplication
    Matrix4 operator*(const Matrix4& other) const {
        Matrix4 result;
        for (int row = 0; row < 4; ++row) {
            for (int col = 0; col < 4; ++col) {
                float sum = 0.0f;
                for (int k = 0; k < 4; ++k) {
                    sum += m[k * 4 + row] * other.m[col * 4 + k];
                }
                result.m[col * 4 + row] = sum;
            }
        }
        return result;
    }

    // Transform a 3D point (w = 1)
    Vector3 transformPoint(const Vector3& v) const {
        float x = m[0] * v.x + m[4] * v.y + m[8]  * v.z + m[12];
        float y = m[1] * v.x + m[5] * v.y + m[9]  * v.z + m[13];
        float z = m[2] * v.x + m[6] * v.y + m[10] * v.z + m[14];
        float w = m[3] * v.x + m[7] * v.y + m[11] * v.z + m[15];

        // Perspective divide
        if (w != 0.0f && w != 1.0f) {
            x /= w;
            y /= w;
            z /= w;
        }

        return Vector3(x, y, z);
    }

    // Create perspective projection matrix
    static Matrix4 perspective(float fovYRadians, float aspect, float nearPlane, float farPlane) {
        Matrix4 result;
        float tanHalfFov = std::tan(fovYRadians / 2.0f);

        result.m[0] = 1.0f / (aspect * tanHalfFov);
        result.m[1] = 0.0f;
        result.m[2] = 0.0f;
        result.m[3] = 0.0f;

        result.m[4] = 0.0f;
        result.m[5] = 1.0f / tanHalfFov;
        result.m[6] = 0.0f;
        result.m[7] = 0.0f;

        result.m[8] = 0.0f;
        result.m[9] = 0.0f;
        result.m[10] = -(farPlane + nearPlane) / (farPlane - nearPlane);
        result.m[11] = -1.0f;

        result.m[12] = 0.0f;
        result.m[13] = 0.0f;
        result.m[14] = -(2.0f * farPlane * nearPlane) / (farPlane - nearPlane);
        result.m[15] = 0.0f;

        return result;
    }

    // Create look-at view matrix
    static Matrix4 lookAt(const Vector3& eye, const Vector3& target, const Vector3& up) {
        Vector3 zAxis = (eye - target).normalized();
        Vector3 xAxis = up.cross(zAxis).normalized();
        Vector3 yAxis = zAxis.cross(xAxis);

        Matrix4 result;
        result.m[0] = xAxis.x;
        result.m[1] = yAxis.x;
        result.m[2] = zAxis.x;
        result.m[3] = 0.0f;

        result.m[4] = xAxis.y;
        result.m[5] = yAxis.y;
        result.m[6] = zAxis.y;
        result.m[7] = 0.0f;

        result.m[8] = xAxis.z;
        result.m[9] = yAxis.z;
        result.m[10] = zAxis.z;
        result.m[11] = 0.0f;

        result.m[12] = -xAxis.dot(eye);
        result.m[13] = -yAxis.dot(eye);
        result.m[14] = -zAxis.dot(eye);
        result.m[15] = 1.0f;

        return result;
    }

    // Create translation matrix
    static Matrix4 translate(const Vector3& translation) {
        Matrix4 result;
        result.m[12] = translation.x;
        result.m[13] = translation.y;
        result.m[14] = translation.z;
        return result;
    }

    // Create rotation matrix around Y axis (yaw)
    static Matrix4 rotateY(float angleRadians) {
        Matrix4 result;
        float c = std::cos(angleRadians);
        float s = std::sin(angleRadians);

        result.m[0] = c;
        result.m[2] = s;
        result.m[8] = -s;
        result.m[10] = c;

        return result;
    }

    // Create rotation matrix around X axis (pitch)
    static Matrix4 rotateX(float angleRadians) {
        Matrix4 result;
        float c = std::cos(angleRadians);
        float s = std::sin(angleRadians);

        result.m[5] = c;
        result.m[6] = -s;
        result.m[9] = s;
        result.m[10] = c;

        return result;
    }
};

// Helper constant
constexpr float PI = 3.14159265358979323846f;

inline float degToRad(float degrees) {
    return degrees * PI / 180.0f;
}

}

#endif // BATTLEZONE_MATH_H