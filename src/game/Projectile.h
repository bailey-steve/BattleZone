#ifndef BATTLEZONE_PROJECTILE_H
#define BATTLEZONE_PROJECTILE_H

#include "math/Math.h"
#include "physics/Collision.h"

namespace BattleZone {

class Renderer;

class Projectile {
public:
    enum class Owner {
        PLAYER,
        ENEMY
    };

    Projectile(const Vector3& position, const Vector3& direction, Owner owner);

    // Update projectile position
    void update(float deltaTime);

    // Rendering
    void render(Renderer& renderer) const;

    // Getters
    const Vector3& getPosition() const { return m_position; }
    const Vector3& getVelocity() const { return m_velocity; }
    AABB getBounds() const { return m_bounds; }
    Owner getOwner() const { return m_owner; }
    bool isAlive() const { return m_alive; }
    float getDistanceTraveled() const { return m_distanceTraveled; }

    // State management
    void setAlive(bool alive) { m_alive = alive; }

    // Constants
    static constexpr float PROJECTILE_SPEED = 30.0f;  // Units per second
    static constexpr float PROJECTILE_MAX_DISTANCE = 100.0f;  // Max travel distance
    static constexpr float PROJECTILE_SIZE = 0.2f;  // Size of projectile

private:
    Vector3 m_position;
    Vector3 m_velocity;
    Owner m_owner;
    bool m_alive;
    float m_distanceTraveled;
    AABB m_bounds;

    void updateBounds();
};

}

#endif // BATTLEZONE_PROJECTILE_H
