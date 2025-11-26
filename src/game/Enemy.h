#ifndef BATTLEZONE_ENEMY_H
#define BATTLEZONE_ENEMY_H

#include "math/Math.h"
#include "physics/Collision.h"
#include <memory>

namespace BattleZone {

// Forward declarations
class Level;
class Player;
class Renderer;
class Projectile;

class Enemy {
public:
    enum class AIState {
        IDLE,
        PATROL,
        CHASE,
        ATTACK
    };

    Enemy(const Vector3& startPosition);

    // Update enemy state with AI logic
    void update(float deltaTime, const Player* player, Level* level, float difficultyLevel = 1.0f);

    // Rendering
    void render(Renderer& renderer) const;

    // Shooting
    std::unique_ptr<Projectile> tryFire(const Player* player, float difficultyLevel = 1.0f);

    // Getters
    const Vector3& getPosition() const { return m_position; }
    float getRotation() const { return m_rotation; }
    AABB getBounds() const { return m_bounds; }
    bool isAlive() const { return m_alive; }
    AIState getState() const { return m_state; }

    // State management
    void setAlive(bool alive) { m_alive = alive; }

    // Movement parameters
    void setMoveSpeed(float speed) { m_moveSpeed = speed; }
    void setRotateSpeed(float speed) { m_rotateSpeed = speed; }

private:
    Vector3 m_position;
    float m_rotation;  // Yaw rotation in radians
    bool m_alive;

    // AI state
    AIState m_state;
    float m_stateTimer;  // Time in current state
    Vector3 m_patrolTarget;  // Target position for patrol
    float m_detectionRange;  // Range to detect player
    float m_attackRange;     // Range to attack player

    // Movement parameters
    float m_moveSpeed;      // Units per second
    float m_rotateSpeed;    // Radians per second

    // Collision
    AABB m_bounds;

    // Shooting
    float m_fireCooldown;
    static constexpr float FIRE_RATE = 2.0f;  // Seconds between shots (slower than player)

    // Tank dimensions (slightly smaller than player)
    static constexpr float TANK_WIDTH = 0.9f;
    static constexpr float TANK_HEIGHT = 0.7f;
    static constexpr float TANK_LENGTH = 1.3f;
    static constexpr float TURRET_HEIGHT = 0.35f;
    static constexpr float BARREL_LENGTH = 0.8f;

    // AI behavior methods
    void updateAI(float deltaTime, const Player* player, Level* level);
    void updateIdle(float deltaTime);
    void updatePatrol(float deltaTime, Level* level);
    void updateChase(float deltaTime, const Player* player, Level* level);
    void updateAttack(float deltaTime, const Player* player);

    void moveTowards(const Vector3& target, float deltaTime, Level* level);
    void rotateTowards(const Vector3& target, float deltaTime);
    float getDistanceToPlayer(const Player* player) const;
    void generateNewPatrolTarget(Level* level);

    void updateBounds();
};

}

#endif // BATTLEZONE_ENEMY_H
