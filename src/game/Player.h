#ifndef BATTLEZONE_PLAYER_H
#define BATTLEZONE_PLAYER_H

#include "math/Math.h"
#include "core/Camera.h"
#include "core/Input.h"
#include "physics/Collision.h"
#include <memory>

namespace BattleZone {

// Forward declarations
class Level;
class Projectile;

class Player {
public:
    Player(const Vector3& startPosition);

    // Update player state based on input (with optional collision checking)
    void update(const Input& input, float deltaTime, Level* level = nullptr);

    // Rendering
    void render(class Renderer& renderer) const;

    // Shooting
    std::unique_ptr<Projectile> tryFire();

    // Getters
    const Vector3& getPosition() const { return m_position; }
    float getRotation() const { return m_rotation; }
    Camera& getCamera() { return m_camera; }
    const Camera& getCamera() const { return m_camera; }
    AABB getBounds() const { return m_bounds; }
    bool isAlive() const { return m_alive; }

    // State management
    void setAlive(bool alive) { m_alive = alive; }

    // Movement parameters
    void setMoveSpeed(float speed) { m_moveSpeed = speed; }
    void setRotateSpeed(float speed) { m_rotateSpeed = speed; }

private:
    Vector3 m_position;
    float m_rotation;  // Yaw rotation in radians
    bool m_alive;

    // Movement parameters
    float m_moveSpeed;      // Units per second
    float m_rotateSpeed;    // Radians per second
    float m_mouseSensitivity;

    // Camera for first-person view
    Camera m_camera;

    // Collision
    AABB m_bounds;

    // Shooting
    float m_fireCooldown;
    static constexpr float FIRE_RATE = 0.5f;  // Seconds between shots

    // Tank dimensions
    static constexpr float TANK_WIDTH = 1.0f;
    static constexpr float TANK_HEIGHT = 0.8f;
    static constexpr float TANK_LENGTH = 1.5f;
    static constexpr float TURRET_HEIGHT = 0.4f;
    static constexpr float BARREL_LENGTH = 1.0f;

    void updateCameraPosition();
    void updateBounds();
};

}

#endif // BATTLEZONE_PLAYER_H
