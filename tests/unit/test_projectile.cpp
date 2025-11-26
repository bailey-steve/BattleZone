#include <gtest/gtest.h>
#include "game/Projectile.h"
#include "math/Math.h"

using namespace BattleZone;

// ==================== Projectile Constructor Tests ====================

TEST(ProjectileTest, PlayerProjectileConstruction) {
    Vector3 position(0.0f, 0.0f, 0.0f);
    Vector3 direction(1.0f, 0.0f, 0.0f);

    Projectile proj(position, direction, Projectile::Owner::PLAYER);

    EXPECT_FLOAT_EQ(proj.getPosition().x, 0.0f);
    EXPECT_FLOAT_EQ(proj.getPosition().y, 0.0f);
    EXPECT_FLOAT_EQ(proj.getPosition().z, 0.0f);
    EXPECT_EQ(proj.getOwner(), Projectile::Owner::PLAYER);
    EXPECT_TRUE(proj.isAlive());
    EXPECT_FLOAT_EQ(proj.getDistanceTraveled(), 0.0f);
}

TEST(ProjectileTest, EnemyProjectileConstruction) {
    Vector3 position(5.0f, 5.0f, 5.0f);
    Vector3 direction(0.0f, 0.0f, -1.0f);

    Projectile proj(position, direction, Projectile::Owner::ENEMY);

    EXPECT_FLOAT_EQ(proj.getPosition().x, 5.0f);
    EXPECT_FLOAT_EQ(proj.getPosition().y, 5.0f);
    EXPECT_FLOAT_EQ(proj.getPosition().z, 5.0f);
    EXPECT_EQ(proj.getOwner(), Projectile::Owner::ENEMY);
    EXPECT_TRUE(proj.isAlive());
}

TEST(ProjectileTest, VelocityNormalized) {
    Vector3 position(0.0f, 0.0f, 0.0f);
    Vector3 direction(3.0f, 4.0f, 0.0f);  // Length 5, not normalized

    Projectile proj(position, direction, Projectile::Owner::PLAYER);

    Vector3 velocity = proj.getVelocity();
    float speed = velocity.length();

    // Velocity should be normalized and scaled by PROJECTILE_SPEED
    EXPECT_NEAR(speed, Projectile::PROJECTILE_SPEED, 0.01f);
}

TEST(ProjectileTest, VelocityDirectionCorrect) {
    Vector3 position(0.0f, 0.0f, 0.0f);
    Vector3 direction(1.0f, 0.0f, 0.0f);

    Projectile proj(position, direction, Projectile::Owner::PLAYER);

    Vector3 velocity = proj.getVelocity();
    Vector3 normalizedVelocity = velocity.normalized();

    EXPECT_NEAR(normalizedVelocity.x, 1.0f, 0.001f);
    EXPECT_NEAR(normalizedVelocity.y, 0.0f, 0.001f);
    EXPECT_NEAR(normalizedVelocity.z, 0.0f, 0.001f);
}

// ==================== Projectile Update Tests ====================

TEST(ProjectileTest, UpdateMovesProjectile) {
    Vector3 position(0.0f, 0.0f, 0.0f);
    Vector3 direction(1.0f, 0.0f, 0.0f);

    Projectile proj(position, direction, Projectile::Owner::PLAYER);

    float deltaTime = 1.0f;
    proj.update(deltaTime);

    Vector3 newPosition = proj.getPosition();

    // After 1 second, should move by PROJECTILE_SPEED units
    EXPECT_NEAR(newPosition.x, Projectile::PROJECTILE_SPEED, 0.01f);
    EXPECT_NEAR(newPosition.y, 0.0f, 0.01f);
    EXPECT_NEAR(newPosition.z, 0.0f, 0.01f);
}

TEST(ProjectileTest, UpdateSmallDeltaTime) {
    Vector3 position(0.0f, 0.0f, 0.0f);
    Vector3 direction(1.0f, 0.0f, 0.0f);

    Projectile proj(position, direction, Projectile::Owner::PLAYER);

    float deltaTime = 0.1f;
    proj.update(deltaTime);

    Vector3 newPosition = proj.getPosition();

    // After 0.1 seconds, should move by PROJECTILE_SPEED * 0.1 units
    EXPECT_NEAR(newPosition.x, Projectile::PROJECTILE_SPEED * 0.1f, 0.01f);
}

TEST(ProjectileTest, UpdateMultipleTimes) {
    Vector3 position(0.0f, 0.0f, 0.0f);
    Vector3 direction(1.0f, 0.0f, 0.0f);

    Projectile proj(position, direction, Projectile::Owner::PLAYER);

    // Update 10 times with 0.1 second delta
    for (int i = 0; i < 10; i++) {
        proj.update(0.1f);
    }

    Vector3 newPosition = proj.getPosition();

    // After 10 * 0.1 = 1 second, should move by PROJECTILE_SPEED units
    EXPECT_NEAR(newPosition.x, Projectile::PROJECTILE_SPEED * 1.0f, 0.01f);
}

TEST(ProjectileTest, UpdateTracksDistance) {
    Vector3 position(0.0f, 0.0f, 0.0f);
    Vector3 direction(1.0f, 0.0f, 0.0f);

    Projectile proj(position, direction, Projectile::Owner::PLAYER);

    proj.update(1.0f);

    float distance = proj.getDistanceTraveled();

    EXPECT_NEAR(distance, Projectile::PROJECTILE_SPEED, 0.01f);
}

TEST(ProjectileTest, UpdateDiesAtMaxDistance) {
    Vector3 position(0.0f, 0.0f, 0.0f);
    Vector3 direction(1.0f, 0.0f, 0.0f);

    Projectile proj(position, direction, Projectile::Owner::PLAYER);

    // Calculate time to reach max distance
    float timeToMaxDistance = Projectile::PROJECTILE_MAX_DISTANCE / Projectile::PROJECTILE_SPEED;

    EXPECT_TRUE(proj.isAlive());

    // Update to just before max distance
    proj.update(timeToMaxDistance * 0.99f);
    EXPECT_TRUE(proj.isAlive());

    // Update past max distance
    proj.update(timeToMaxDistance * 0.1f);
    EXPECT_FALSE(proj.isAlive());
}

TEST(ProjectileTest, DeadProjectileDoesNotUpdate) {
    Vector3 position(0.0f, 0.0f, 0.0f);
    Vector3 direction(1.0f, 0.0f, 0.0f);

    Projectile proj(position, direction, Projectile::Owner::PLAYER);

    proj.setAlive(false);
    Vector3 oldPosition = proj.getPosition();

    proj.update(1.0f);

    Vector3 newPosition = proj.getPosition();

    // Position should not change
    EXPECT_FLOAT_EQ(newPosition.x, oldPosition.x);
    EXPECT_FLOAT_EQ(newPosition.y, oldPosition.y);
    EXPECT_FLOAT_EQ(newPosition.z, oldPosition.z);
}

// ==================== Projectile Bounds Tests ====================

TEST(ProjectileTest, BoundsUpdatedOnConstruction) {
    Vector3 position(5.0f, 10.0f, 15.0f);
    Vector3 direction(1.0f, 0.0f, 0.0f);

    Projectile proj(position, direction, Projectile::Owner::PLAYER);

    AABB bounds = proj.getBounds();
    Vector3 center = bounds.getCenter();

    EXPECT_NEAR(center.x, position.x, 0.01f);
    EXPECT_NEAR(center.y, position.y, 0.01f);
    EXPECT_NEAR(center.z, position.z, 0.01f);
}

TEST(ProjectileTest, BoundsUpdatedAfterMovement) {
    Vector3 position(0.0f, 0.0f, 0.0f);
    Vector3 direction(1.0f, 0.0f, 0.0f);

    Projectile proj(position, direction, Projectile::Owner::PLAYER);

    proj.update(1.0f);

    AABB bounds = proj.getBounds();
    Vector3 center = bounds.getCenter();

    // Bounds should follow projectile position
    Vector3 projPos = proj.getPosition();
    EXPECT_NEAR(center.x, projPos.x, 0.01f);
    EXPECT_NEAR(center.y, projPos.y, 0.01f);
    EXPECT_NEAR(center.z, projPos.z, 0.01f);
}

TEST(ProjectileTest, BoundsHaveCorrectSize) {
    Vector3 position(0.0f, 0.0f, 0.0f);
    Vector3 direction(1.0f, 0.0f, 0.0f);

    Projectile proj(position, direction, Projectile::Owner::PLAYER);

    AABB bounds = proj.getBounds();
    Vector3 halfExtents = bounds.getHalfExtents();

    float expectedHalfSize = Projectile::PROJECTILE_SIZE / 2.0f;

    EXPECT_NEAR(halfExtents.x, expectedHalfSize, 0.01f);
    EXPECT_NEAR(halfExtents.y, expectedHalfSize, 0.01f);
    EXPECT_NEAR(halfExtents.z, expectedHalfSize, 0.01f);
}

// ==================== Projectile State Management Tests ====================

TEST(ProjectileTest, SetAliveWorks) {
    Vector3 position(0.0f, 0.0f, 0.0f);
    Vector3 direction(1.0f, 0.0f, 0.0f);

    Projectile proj(position, direction, Projectile::Owner::PLAYER);

    EXPECT_TRUE(proj.isAlive());

    proj.setAlive(false);
    EXPECT_FALSE(proj.isAlive());

    proj.setAlive(true);
    EXPECT_TRUE(proj.isAlive());
}

// ==================== Projectile Physics Tests ====================

TEST(ProjectileTest, DiagonalMovement) {
    Vector3 position(0.0f, 0.0f, 0.0f);
    Vector3 direction(1.0f, 1.0f, 0.0f);  // 45 degree angle

    Projectile proj(position, direction, Projectile::Owner::PLAYER);

    proj.update(1.0f);

    Vector3 newPosition = proj.getPosition();

    // Should move equal amounts in x and y
    EXPECT_NEAR(newPosition.x, newPosition.y, 0.01f);

    // Total distance should be PROJECTILE_SPEED
    float distance = newPosition.length();
    EXPECT_NEAR(distance, Projectile::PROJECTILE_SPEED, 0.01f);
}

TEST(ProjectileTest, VerticalMovement) {
    Vector3 position(0.0f, 0.0f, 0.0f);
    Vector3 direction(0.0f, 1.0f, 0.0f);

    Projectile proj(position, direction, Projectile::Owner::PLAYER);

    proj.update(1.0f);

    Vector3 newPosition = proj.getPosition();

    EXPECT_NEAR(newPosition.x, 0.0f, 0.01f);
    EXPECT_NEAR(newPosition.y, Projectile::PROJECTILE_SPEED, 0.01f);
    EXPECT_NEAR(newPosition.z, 0.0f, 0.01f);
}

TEST(ProjectileTest, NegativeDirection) {
    Vector3 position(0.0f, 0.0f, 0.0f);
    Vector3 direction(-1.0f, 0.0f, 0.0f);

    Projectile proj(position, direction, Projectile::Owner::PLAYER);

    proj.update(1.0f);

    Vector3 newPosition = proj.getPosition();

    EXPECT_NEAR(newPosition.x, -Projectile::PROJECTILE_SPEED, 0.01f);
    EXPECT_NEAR(newPosition.y, 0.0f, 0.01f);
    EXPECT_NEAR(newPosition.z, 0.0f, 0.01f);
}

// ==================== Integration Tests ====================

TEST(ProjectileTest, FullLifecycleScenario) {
    Vector3 startPos(0.0f, 0.0f, 0.0f);
    Vector3 direction(1.0f, 0.0f, 0.0f);

    Projectile proj(startPos, direction, Projectile::Owner::PLAYER);

    // Initial state
    EXPECT_TRUE(proj.isAlive());
    EXPECT_FLOAT_EQ(proj.getDistanceTraveled(), 0.0f);

    // Simulate at 60 FPS
    float deltaTime = 1.0f / 60.0f;
    int frameCount = 0;
    float maxTime = Projectile::PROJECTILE_MAX_DISTANCE / Projectile::PROJECTILE_SPEED + 1.0f;
    int maxFrames = static_cast<int>(maxTime * 60.0f);

    while (proj.isAlive() && frameCount < maxFrames) {
        proj.update(deltaTime);
        frameCount++;
    }

    // Should eventually die from max distance
    EXPECT_FALSE(proj.isAlive());
    EXPECT_GE(proj.getDistanceTraveled(), Projectile::PROJECTILE_MAX_DISTANCE);
}

TEST(ProjectileTest, CollisionDetectionScenario) {
    Vector3 projectilePos(0.0f, 0.0f, 0.0f);
    Vector3 direction(1.0f, 0.0f, 0.0f);

    Projectile proj(projectilePos, direction, Projectile::Owner::PLAYER);

    // Create a target at x=10
    AABB target = AABB::fromCenterSize(Vector3(10.0f, 0.0f, 0.0f), 2.0f, 2.0f, 2.0f);

    // Projectile should not initially hit target
    EXPECT_FALSE(proj.getBounds().intersects(target));

    // Update until it reaches the target area
    float timeToTarget = 10.0f / Projectile::PROJECTILE_SPEED;
    proj.update(timeToTarget);

    // Now it should be hitting or very close
    Vector3 finalPos = proj.getPosition();
    EXPECT_NEAR(finalPos.x, 10.0f, 0.5f);

    // Check if bounds intersect
    bool hit = proj.getBounds().intersects(target);
    EXPECT_TRUE(hit);
}

TEST(ProjectileTest, PlayerVsEnemyProjectiles) {
    Vector3 position(0.0f, 0.0f, 0.0f);
    Vector3 direction(1.0f, 0.0f, 0.0f);

    Projectile playerProj(position, direction, Projectile::Owner::PLAYER);
    Projectile enemyProj(position, direction, Projectile::Owner::ENEMY);

    EXPECT_EQ(playerProj.getOwner(), Projectile::Owner::PLAYER);
    EXPECT_EQ(enemyProj.getOwner(), Projectile::Owner::ENEMY);
    EXPECT_NE(playerProj.getOwner(), enemyProj.getOwner());
}

