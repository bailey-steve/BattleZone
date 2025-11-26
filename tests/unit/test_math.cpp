#include <gtest/gtest.h>
#include "math/Math.h"
#include <cmath>

using namespace BattleZone;

// Helper function to compare floats with tolerance
bool floatEquals(float a, float b, float epsilon = 0.0001f) {
    return std::abs(a - b) < epsilon;
}

bool vectorEquals(const Vector3& a, const Vector3& b, float epsilon = 0.0001f) {
    return floatEquals(a.x, b.x, epsilon) &&
           floatEquals(a.y, b.y, epsilon) &&
           floatEquals(a.z, b.z, epsilon);
}

// ==================== Vector3 Tests ====================

TEST(Vector3Test, DefaultConstructor) {
    Vector3 v;
    EXPECT_FLOAT_EQ(v.x, 0.0f);
    EXPECT_FLOAT_EQ(v.y, 0.0f);
    EXPECT_FLOAT_EQ(v.z, 0.0f);
}

TEST(Vector3Test, ParameterizedConstructor) {
    Vector3 v(1.0f, 2.0f, 3.0f);
    EXPECT_FLOAT_EQ(v.x, 1.0f);
    EXPECT_FLOAT_EQ(v.y, 2.0f);
    EXPECT_FLOAT_EQ(v.z, 3.0f);
}

TEST(Vector3Test, Addition) {
    Vector3 v1(1.0f, 2.0f, 3.0f);
    Vector3 v2(4.0f, 5.0f, 6.0f);
    Vector3 result = v1 + v2;

    EXPECT_FLOAT_EQ(result.x, 5.0f);
    EXPECT_FLOAT_EQ(result.y, 7.0f);
    EXPECT_FLOAT_EQ(result.z, 9.0f);
}

TEST(Vector3Test, Subtraction) {
    Vector3 v1(4.0f, 5.0f, 6.0f);
    Vector3 v2(1.0f, 2.0f, 3.0f);
    Vector3 result = v1 - v2;

    EXPECT_FLOAT_EQ(result.x, 3.0f);
    EXPECT_FLOAT_EQ(result.y, 3.0f);
    EXPECT_FLOAT_EQ(result.z, 3.0f);
}

TEST(Vector3Test, ScalarMultiplication) {
    Vector3 v(1.0f, 2.0f, 3.0f);
    Vector3 result = v * 2.0f;

    EXPECT_FLOAT_EQ(result.x, 2.0f);
    EXPECT_FLOAT_EQ(result.y, 4.0f);
    EXPECT_FLOAT_EQ(result.z, 6.0f);
}

TEST(Vector3Test, DotProduct) {
    Vector3 v1(1.0f, 2.0f, 3.0f);
    Vector3 v2(4.0f, 5.0f, 6.0f);
    float result = v1.dot(v2);

    // 1*4 + 2*5 + 3*6 = 4 + 10 + 18 = 32
    EXPECT_FLOAT_EQ(result, 32.0f);
}

TEST(Vector3Test, DotProductPerpendicular) {
    Vector3 v1(1.0f, 0.0f, 0.0f);
    Vector3 v2(0.0f, 1.0f, 0.0f);
    float result = v1.dot(v2);

    EXPECT_FLOAT_EQ(result, 0.0f);
}

TEST(Vector3Test, CrossProduct) {
    Vector3 v1(1.0f, 0.0f, 0.0f);
    Vector3 v2(0.0f, 1.0f, 0.0f);
    Vector3 result = v1.cross(v2);

    EXPECT_FLOAT_EQ(result.x, 0.0f);
    EXPECT_FLOAT_EQ(result.y, 0.0f);
    EXPECT_FLOAT_EQ(result.z, 1.0f);
}

TEST(Vector3Test, CrossProductAnticommutative) {
    Vector3 v1(1.0f, 2.0f, 3.0f);
    Vector3 v2(4.0f, 5.0f, 6.0f);
    Vector3 cross1 = v1.cross(v2);
    Vector3 cross2 = v2.cross(v1);

    EXPECT_FLOAT_EQ(cross1.x, -cross2.x);
    EXPECT_FLOAT_EQ(cross1.y, -cross2.y);
    EXPECT_FLOAT_EQ(cross1.z, -cross2.z);
}

TEST(Vector3Test, Length) {
    Vector3 v(3.0f, 4.0f, 0.0f);
    float length = v.length();

    EXPECT_FLOAT_EQ(length, 5.0f);  // 3-4-5 triangle
}

TEST(Vector3Test, LengthZeroVector) {
    Vector3 v(0.0f, 0.0f, 0.0f);
    float length = v.length();

    EXPECT_FLOAT_EQ(length, 0.0f);
}

TEST(Vector3Test, Normalized) {
    Vector3 v(3.0f, 4.0f, 0.0f);
    Vector3 normalized = v.normalized();

    EXPECT_FLOAT_EQ(normalized.x, 0.6f);
    EXPECT_FLOAT_EQ(normalized.y, 0.8f);
    EXPECT_FLOAT_EQ(normalized.z, 0.0f);
    EXPECT_NEAR(normalized.length(), 1.0f, 0.0001f);
}

TEST(Vector3Test, NormalizedZeroVector) {
    Vector3 v(0.0f, 0.0f, 0.0f);
    Vector3 normalized = v.normalized();

    // Should return zero vector when normalizing zero vector
    EXPECT_FLOAT_EQ(normalized.x, 0.0f);
    EXPECT_FLOAT_EQ(normalized.y, 0.0f);
    EXPECT_FLOAT_EQ(normalized.z, 0.0f);
}

// ==================== Matrix4 Tests ====================

TEST(Matrix4Test, DefaultConstructorCreatesIdentity) {
    Matrix4 mat;

    // Check diagonal is 1
    EXPECT_FLOAT_EQ(mat.m[0], 1.0f);
    EXPECT_FLOAT_EQ(mat.m[5], 1.0f);
    EXPECT_FLOAT_EQ(mat.m[10], 1.0f);
    EXPECT_FLOAT_EQ(mat.m[15], 1.0f);

    // Check rest are 0
    EXPECT_FLOAT_EQ(mat.m[1], 0.0f);
    EXPECT_FLOAT_EQ(mat.m[2], 0.0f);
    EXPECT_FLOAT_EQ(mat.m[4], 0.0f);
}

TEST(Matrix4Test, IdentityFunction) {
    Matrix4 mat;
    mat.m[0] = 999.0f;  // Corrupt it
    mat.identity();

    // Verify it's identity again
    EXPECT_FLOAT_EQ(mat.m[0], 1.0f);
    EXPECT_FLOAT_EQ(mat.m[5], 1.0f);
    EXPECT_FLOAT_EQ(mat.m[10], 1.0f);
    EXPECT_FLOAT_EQ(mat.m[15], 1.0f);
}

TEST(Matrix4Test, TransformPointWithIdentity) {
    Matrix4 identity;
    Vector3 v(1.0f, 2.0f, 3.0f);
    Vector3 result = identity.transformPoint(v);

    EXPECT_FLOAT_EQ(result.x, v.x);
    EXPECT_FLOAT_EQ(result.y, v.y);
    EXPECT_FLOAT_EQ(result.z, v.z);
}

TEST(Matrix4Test, MatrixMultiplicationWithIdentity) {
    Matrix4 identity;
    Matrix4 other;
    other.m[12] = 5.0f;  // Add translation

    Matrix4 result = identity * other;

    EXPECT_FLOAT_EQ(result.m[12], 5.0f);
    EXPECT_FLOAT_EQ(result.m[0], 1.0f);
}

TEST(Matrix4Test, Translation) {
    Vector3 translation(5.0f, 10.0f, 15.0f);
    Matrix4 mat = Matrix4::translate(translation);

    EXPECT_FLOAT_EQ(mat.m[12], 5.0f);
    EXPECT_FLOAT_EQ(mat.m[13], 10.0f);
    EXPECT_FLOAT_EQ(mat.m[14], 15.0f);

    // Transform a point
    Vector3 point(1.0f, 2.0f, 3.0f);
    Vector3 result = mat.transformPoint(point);

    EXPECT_FLOAT_EQ(result.x, 6.0f);
    EXPECT_FLOAT_EQ(result.y, 12.0f);
    EXPECT_FLOAT_EQ(result.z, 18.0f);
}

TEST(Matrix4Test, RotateYBy90Degrees) {
    Matrix4 mat = Matrix4::rotateY(PI / 2.0f);  // 90 degrees

    Vector3 point(1.0f, 0.0f, 0.0f);
    Vector3 result = mat.transformPoint(point);

    // After 90° rotation around Y, (1,0,0) should become approximately (0,0,-1)
    EXPECT_NEAR(result.x, 0.0f, 0.0001f);
    EXPECT_NEAR(result.y, 0.0f, 0.0001f);
    EXPECT_NEAR(result.z, -1.0f, 0.0001f);
}

TEST(Matrix4Test, RotateYBy180Degrees) {
    Matrix4 mat = Matrix4::rotateY(PI);  // 180 degrees

    Vector3 point(1.0f, 0.0f, 0.0f);
    Vector3 result = mat.transformPoint(point);

    // After 180° rotation around Y, (1,0,0) should become (-1,0,0)
    EXPECT_NEAR(result.x, -1.0f, 0.0001f);
    EXPECT_NEAR(result.y, 0.0f, 0.0001f);
    EXPECT_NEAR(result.z, 0.0f, 0.0001f);
}

TEST(Matrix4Test, RotateX90Degrees) {
    Matrix4 mat = Matrix4::rotateX(PI / 2.0f);  // 90 degrees

    Vector3 point(0.0f, 1.0f, 0.0f);
    Vector3 result = mat.transformPoint(point);

    // After 90° rotation around X, (0,1,0) should become (0,0,1)
    EXPECT_NEAR(result.x, 0.0f, 0.0001f);
    EXPECT_NEAR(result.y, 0.0f, 0.0001f);
    EXPECT_NEAR(result.z, 1.0f, 0.0001f);
}

TEST(Matrix4Test, LookAtMatrixBasic) {
    Vector3 eye(0.0f, 0.0f, 5.0f);
    Vector3 target(0.0f, 0.0f, 0.0f);
    Vector3 up(0.0f, 1.0f, 0.0f);

    Matrix4 viewMatrix = Matrix4::lookAt(eye, target, up);

    // View matrix should be valid (not all zeros)
    bool hasNonZero = false;
    for (int i = 0; i < 16; i++) {
        if (viewMatrix.m[i] != 0.0f) {
            hasNonZero = true;
            break;
        }
    }
    EXPECT_TRUE(hasNonZero);
}

TEST(Matrix4Test, PerspectiveMatrixCreation) {
    float fov = degToRad(60.0f);
    float aspect = 16.0f / 9.0f;
    float nearPlane = 0.1f;
    float farPlane = 100.0f;

    Matrix4 projMatrix = Matrix4::perspective(fov, aspect, nearPlane, farPlane);

    // Perspective matrix should have specific properties
    // m[11] should be -1 for perspective divide
    EXPECT_FLOAT_EQ(projMatrix.m[11], -1.0f);

    // m[15] should be 0 for perspective projection
    EXPECT_FLOAT_EQ(projMatrix.m[15], 0.0f);
}

TEST(Matrix4Test, CombinedTransformations) {
    // Translate then rotate
    Matrix4 translate = Matrix4::translate(Vector3(5.0f, 0.0f, 0.0f));
    Matrix4 rotate = Matrix4::rotateY(PI / 2.0f);

    Matrix4 combined = rotate * translate;

    Vector3 point(0.0f, 0.0f, 0.0f);
    Vector3 result = combined.transformPoint(point);

    // Point at origin, translated by (5,0,0), then rotated 90° around Y
    // Should end up at approximately (0,0,-5)
    EXPECT_NEAR(result.x, 0.0f, 0.0001f);
    EXPECT_NEAR(result.y, 0.0f, 0.0001f);
    EXPECT_NEAR(result.z, -5.0f, 0.0001f);
}

// ==================== Utility Function Tests ====================

TEST(MathUtilsTest, DegToRad) {
    EXPECT_NEAR(degToRad(0.0f), 0.0f, 0.0001f);
    EXPECT_NEAR(degToRad(90.0f), PI / 2.0f, 0.0001f);
    EXPECT_NEAR(degToRad(180.0f), PI, 0.0001f);
    EXPECT_NEAR(degToRad(360.0f), 2.0f * PI, 0.0001f);
}

TEST(MathUtilsTest, PIConstant) {
    EXPECT_NEAR(PI, 3.14159265358979323846f, 0.0001f);
}

