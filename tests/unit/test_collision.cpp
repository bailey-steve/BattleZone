#include <gtest/gtest.h>
#include "physics/Collision.h"

using namespace BattleZone;

// ==================== AABB Constructor Tests ====================

TEST(AABBTest, DefaultConstructor) {
    AABB box;

    EXPECT_FLOAT_EQ(box.min.x, 0.0f);
    EXPECT_FLOAT_EQ(box.min.y, 0.0f);
    EXPECT_FLOAT_EQ(box.min.z, 0.0f);
    EXPECT_FLOAT_EQ(box.max.x, 0.0f);
    EXPECT_FLOAT_EQ(box.max.y, 0.0f);
    EXPECT_FLOAT_EQ(box.max.z, 0.0f);
}

TEST(AABBTest, ParameterizedConstructor) {
    Vector3 minCorner(1.0f, 2.0f, 3.0f);
    Vector3 maxCorner(4.0f, 5.0f, 6.0f);
    AABB box(minCorner, maxCorner);

    EXPECT_FLOAT_EQ(box.min.x, 1.0f);
    EXPECT_FLOAT_EQ(box.min.y, 2.0f);
    EXPECT_FLOAT_EQ(box.min.z, 3.0f);
    EXPECT_FLOAT_EQ(box.max.x, 4.0f);
    EXPECT_FLOAT_EQ(box.max.y, 5.0f);
    EXPECT_FLOAT_EQ(box.max.z, 6.0f);
}

TEST(AABBTest, FromCenterSize) {
    Vector3 center(0.0f, 0.0f, 0.0f);
    AABB box = AABB::fromCenterSize(center, 4.0f, 6.0f, 8.0f);

    EXPECT_FLOAT_EQ(box.min.x, -2.0f);
    EXPECT_FLOAT_EQ(box.min.y, -3.0f);
    EXPECT_FLOAT_EQ(box.min.z, -4.0f);
    EXPECT_FLOAT_EQ(box.max.x, 2.0f);
    EXPECT_FLOAT_EQ(box.max.y, 3.0f);
    EXPECT_FLOAT_EQ(box.max.z, 4.0f);
}

TEST(AABBTest, FromCenterSizeOffset) {
    Vector3 center(10.0f, 20.0f, 30.0f);
    AABB box = AABB::fromCenterSize(center, 2.0f, 4.0f, 6.0f);

    EXPECT_FLOAT_EQ(box.min.x, 9.0f);
    EXPECT_FLOAT_EQ(box.min.y, 18.0f);
    EXPECT_FLOAT_EQ(box.min.z, 27.0f);
    EXPECT_FLOAT_EQ(box.max.x, 11.0f);
    EXPECT_FLOAT_EQ(box.max.y, 22.0f);
    EXPECT_FLOAT_EQ(box.max.z, 33.0f);
}

// ==================== AABB Intersection Tests ====================

TEST(AABBTest, IntersectsIdenticalBoxes) {
    AABB box1(Vector3(0, 0, 0), Vector3(1, 1, 1));
    AABB box2(Vector3(0, 0, 0), Vector3(1, 1, 1));

    EXPECT_TRUE(box1.intersects(box2));
    EXPECT_TRUE(box2.intersects(box1));
}

TEST(AABBTest, IntersectsOverlapping) {
    AABB box1(Vector3(0, 0, 0), Vector3(2, 2, 2));
    AABB box2(Vector3(1, 1, 1), Vector3(3, 3, 3));

    EXPECT_TRUE(box1.intersects(box2));
    EXPECT_TRUE(box2.intersects(box1));
}

TEST(AABBTest, IntersectsContained) {
    AABB box1(Vector3(0, 0, 0), Vector3(10, 10, 10));
    AABB box2(Vector3(2, 2, 2), Vector3(5, 5, 5));

    EXPECT_TRUE(box1.intersects(box2));
    EXPECT_TRUE(box2.intersects(box1));
}

TEST(AABBTest, IntersectsEdgeTouching) {
    // Boxes touching at edges should intersect
    AABB box1(Vector3(0, 0, 0), Vector3(1, 1, 1));
    AABB box2(Vector3(1, 0, 0), Vector3(2, 1, 1));

    EXPECT_TRUE(box1.intersects(box2));
    EXPECT_TRUE(box2.intersects(box1));
}

TEST(AABBTest, DoesNotIntersectSeparatedX) {
    AABB box1(Vector3(0, 0, 0), Vector3(1, 1, 1));
    AABB box2(Vector3(2, 0, 0), Vector3(3, 1, 1));

    EXPECT_FALSE(box1.intersects(box2));
    EXPECT_FALSE(box2.intersects(box1));
}

TEST(AABBTest, DoesNotIntersectSeparatedY) {
    AABB box1(Vector3(0, 0, 0), Vector3(1, 1, 1));
    AABB box2(Vector3(0, 2, 0), Vector3(1, 3, 1));

    EXPECT_FALSE(box1.intersects(box2));
    EXPECT_FALSE(box2.intersects(box1));
}

TEST(AABBTest, DoesNotIntersectSeparatedZ) {
    AABB box1(Vector3(0, 0, 0), Vector3(1, 1, 1));
    AABB box2(Vector3(0, 0, 2), Vector3(1, 1, 3));

    EXPECT_FALSE(box1.intersects(box2));
    EXPECT_FALSE(box2.intersects(box1));
}

TEST(AABBTest, DoesNotIntersectDiagonallySeparated) {
    AABB box1(Vector3(0, 0, 0), Vector3(1, 1, 1));
    AABB box2(Vector3(5, 5, 5), Vector3(6, 6, 6));

    EXPECT_FALSE(box1.intersects(box2));
    EXPECT_FALSE(box2.intersects(box1));
}

// ==================== AABB Contains Tests ====================

TEST(AABBTest, ContainsPointInside) {
    AABB box(Vector3(0, 0, 0), Vector3(10, 10, 10));
    Vector3 point(5, 5, 5);

    EXPECT_TRUE(box.contains(point));
}

TEST(AABBTest, ContainsPointOnMinCorner) {
    AABB box(Vector3(0, 0, 0), Vector3(10, 10, 10));
    Vector3 point(0, 0, 0);

    EXPECT_TRUE(box.contains(point));
}

TEST(AABBTest, ContainsPointOnMaxCorner) {
    AABB box(Vector3(0, 0, 0), Vector3(10, 10, 10));
    Vector3 point(10, 10, 10);

    EXPECT_TRUE(box.contains(point));
}

TEST(AABBTest, ContainsPointOnEdge) {
    AABB box(Vector3(0, 0, 0), Vector3(10, 10, 10));
    Vector3 point(5, 10, 5);

    EXPECT_TRUE(box.contains(point));
}

TEST(AABBTest, DoesNotContainPointOutsideX) {
    AABB box(Vector3(0, 0, 0), Vector3(10, 10, 10));
    Vector3 point(15, 5, 5);

    EXPECT_FALSE(box.contains(point));
}

TEST(AABBTest, DoesNotContainPointOutsideY) {
    AABB box(Vector3(0, 0, 0), Vector3(10, 10, 10));
    Vector3 point(5, 15, 5);

    EXPECT_FALSE(box.contains(point));
}

TEST(AABBTest, DoesNotContainPointOutsideZ) {
    AABB box(Vector3(0, 0, 0), Vector3(10, 10, 10));
    Vector3 point(5, 5, 15);

    EXPECT_FALSE(box.contains(point));
}

TEST(AABBTest, DoesNotContainPointBelowMin) {
    AABB box(Vector3(5, 5, 5), Vector3(10, 10, 10));
    Vector3 point(0, 0, 0);

    EXPECT_FALSE(box.contains(point));
}

// ==================== AABB GetCenter Tests ====================

TEST(AABBTest, GetCenterOrigin) {
    AABB box(Vector3(-1, -1, -1), Vector3(1, 1, 1));
    Vector3 center = box.getCenter();

    EXPECT_FLOAT_EQ(center.x, 0.0f);
    EXPECT_FLOAT_EQ(center.y, 0.0f);
    EXPECT_FLOAT_EQ(center.z, 0.0f);
}

TEST(AABBTest, GetCenterOffset) {
    AABB box(Vector3(0, 0, 0), Vector3(10, 10, 10));
    Vector3 center = box.getCenter();

    EXPECT_FLOAT_EQ(center.x, 5.0f);
    EXPECT_FLOAT_EQ(center.y, 5.0f);
    EXPECT_FLOAT_EQ(center.z, 5.0f);
}

TEST(AABBTest, GetCenterAsymmetric) {
    AABB box(Vector3(2, 3, 4), Vector3(8, 11, 10));
    Vector3 center = box.getCenter();

    EXPECT_FLOAT_EQ(center.x, 5.0f);
    EXPECT_FLOAT_EQ(center.y, 7.0f);
    EXPECT_FLOAT_EQ(center.z, 7.0f);
}

// ==================== AABB GetHalfExtents Tests ====================

TEST(AABBTest, GetHalfExtentsUniform) {
    AABB box(Vector3(-2, -2, -2), Vector3(2, 2, 2));
    Vector3 halfExtents = box.getHalfExtents();

    EXPECT_FLOAT_EQ(halfExtents.x, 2.0f);
    EXPECT_FLOAT_EQ(halfExtents.y, 2.0f);
    EXPECT_FLOAT_EQ(halfExtents.z, 2.0f);
}

TEST(AABBTest, GetHalfExtentsNonUniform) {
    AABB box(Vector3(0, 0, 0), Vector3(10, 20, 30));
    Vector3 halfExtents = box.getHalfExtents();

    EXPECT_FLOAT_EQ(halfExtents.x, 5.0f);
    EXPECT_FLOAT_EQ(halfExtents.y, 10.0f);
    EXPECT_FLOAT_EQ(halfExtents.z, 15.0f);
}

TEST(AABBTest, GetHalfExtentsZeroBox) {
    AABB box(Vector3(5, 5, 5), Vector3(5, 5, 5));
    Vector3 halfExtents = box.getHalfExtents();

    EXPECT_FLOAT_EQ(halfExtents.x, 0.0f);
    EXPECT_FLOAT_EQ(halfExtents.y, 0.0f);
    EXPECT_FLOAT_EQ(halfExtents.z, 0.0f);
}

// ==================== Integration Tests ====================

TEST(AABBTest, CreateFromCenterAndVerifyProperties) {
    Vector3 center(10.0f, 20.0f, 30.0f);
    float width = 4.0f, height = 6.0f, depth = 8.0f;

    AABB box = AABB::fromCenterSize(center, width, height, depth);

    // Verify center matches
    Vector3 calculatedCenter = box.getCenter();
    EXPECT_FLOAT_EQ(calculatedCenter.x, center.x);
    EXPECT_FLOAT_EQ(calculatedCenter.y, center.y);
    EXPECT_FLOAT_EQ(calculatedCenter.z, center.z);

    // Verify half extents
    Vector3 halfExtents = box.getHalfExtents();
    EXPECT_FLOAT_EQ(halfExtents.x, width / 2.0f);
    EXPECT_FLOAT_EQ(halfExtents.y, height / 2.0f);
    EXPECT_FLOAT_EQ(halfExtents.z, depth / 2.0f);

    // Verify center is contained
    EXPECT_TRUE(box.contains(center));
}

TEST(AABBTest, MovingBoxesCollisionScenario) {
    // Simulate two moving boxes
    AABB box1 = AABB::fromCenterSize(Vector3(0, 0, 0), 2, 2, 2);
    AABB box2 = AABB::fromCenterSize(Vector3(10, 0, 0), 2, 2, 2);

    // Initially separated
    EXPECT_FALSE(box1.intersects(box2));

    // Move box2 towards box1
    box2 = AABB::fromCenterSize(Vector3(2.5f, 0, 0), 2, 2, 2);
    EXPECT_TRUE(box1.intersects(box2));

    // Move box2 on top of box1
    box2 = AABB::fromCenterSize(Vector3(0, 0, 0), 2, 2, 2);
    EXPECT_TRUE(box1.intersects(box2));
}

TEST(AABBTest, ProjectileCollisionScenario) {
    // Tank bounding box
    AABB tank = AABB::fromCenterSize(Vector3(0, 0, 0), 1.5f, 0.8f, 1.0f);

    // Small projectile approaching tank
    AABB projectile = AABB::fromCenterSize(Vector3(5, 0, 0), 0.2f, 0.2f, 0.2f);

    EXPECT_FALSE(tank.intersects(projectile));

    // Projectile hits tank
    projectile = AABB::fromCenterSize(Vector3(0.5f, 0, 0), 0.2f, 0.2f, 0.2f);
    EXPECT_TRUE(tank.intersects(projectile));
}

