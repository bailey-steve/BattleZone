#include "game/Enemy.h"
#include "game/Player.h"
#include "game/Level.h"
#include "game/Projectile.h"
#include "renderer/Renderer.h"
#include <cmath>
#include <cstdlib>

namespace BattleZone {

Enemy::Enemy(const Vector3& startPosition)
    : m_position(startPosition)
    , m_rotation(0.0f)
    , m_alive(true)
    , m_state(AIState::PATROL)
    , m_stateTimer(0.0f)
    , m_patrolTarget(startPosition)
    , m_detectionRange(20.0f)
    , m_attackRange(15.0f)
    , m_moveSpeed(3.0f)  // Slower than player
    , m_rotateSpeed(1.5f)
    , m_fireCooldown(0.0f)
{
    updateBounds();
}

void Enemy::update(float deltaTime, const Player* player, Level* level, float difficultyLevel) {
    if (!m_alive) return;

    m_stateTimer += deltaTime;

    // Update fire cooldown
    if (m_fireCooldown > 0.0f) {
        m_fireCooldown -= deltaTime;
    }

    // Adjust detection range based on difficulty (50% at start, 100% at max difficulty)
    float baseMoveSpeed = 3.0f;
    float baseDetectionRange = 20.0f;

    m_moveSpeed = baseMoveSpeed * (0.5f + 0.5f * difficultyLevel);  // 1.5 to 3.0 units/sec
    m_detectionRange = baseDetectionRange * (0.5f + 0.5f * difficultyLevel);  // 10 to 20 units

    updateAI(deltaTime, player, level);
    updateBounds();
}

void Enemy::updateAI(float deltaTime, const Player* player, Level* level) {
    if (!player) {
        updateIdle(deltaTime);
        return;
    }

    float distanceToPlayer = getDistanceToPlayer(player);

    // State transitions
    switch (m_state) {
        case AIState::IDLE:
            if (distanceToPlayer < m_detectionRange) {
                m_state = AIState::CHASE;
                m_stateTimer = 0.0f;
            } else if (m_stateTimer > 2.0f) {
                m_state = AIState::PATROL;
                m_stateTimer = 0.0f;
                generateNewPatrolTarget(level);
            }
            break;

        case AIState::PATROL:
            if (distanceToPlayer < m_detectionRange) {
                m_state = AIState::CHASE;
                m_stateTimer = 0.0f;
            }
            updatePatrol(deltaTime, level);
            break;

        case AIState::CHASE:
            if (distanceToPlayer > m_detectionRange * 1.5f) {
                m_state = AIState::PATROL;
                m_stateTimer = 0.0f;
                generateNewPatrolTarget(level);
            } else if (distanceToPlayer < m_attackRange) {
                m_state = AIState::ATTACK;
                m_stateTimer = 0.0f;
            } else {
                updateChase(deltaTime, player, level);
            }
            break;

        case AIState::ATTACK:
            if (distanceToPlayer > m_attackRange * 1.2f) {
                m_state = AIState::CHASE;
                m_stateTimer = 0.0f;
            } else {
                updateAttack(deltaTime, player);
            }
            break;
    }
}

void Enemy::updateIdle(float deltaTime) {
    // Just stand still
}

void Enemy::updatePatrol(float deltaTime, Level* level) {
    // Check if reached patrol target
    Vector3 toTarget = m_patrolTarget - m_position;
    toTarget.y = 0.0f;
    float distance = toTarget.length();

    if (distance < 2.0f || m_stateTimer > 10.0f) {
        // Generate new patrol target
        generateNewPatrolTarget(level);
        m_stateTimer = 0.0f;
    } else {
        // Move towards patrol target
        moveTowards(m_patrolTarget, deltaTime, level);
    }
}

void Enemy::updateChase(float deltaTime, const Player* player, Level* level) {
    if (!player) return;

    // Chase the player
    moveTowards(player->getPosition(), deltaTime, level);
}

void Enemy::updateAttack(float deltaTime, const Player* player) {
    if (!player) return;

    // Rotate to face player (tracking behavior)
    rotateTowards(player->getPosition(), deltaTime);

    // TODO: In Milestone 6, this is where we'll fire projectiles
}

void Enemy::moveTowards(const Vector3& target, float deltaTime, Level* level) {
    // Rotate towards target
    rotateTowards(target, deltaTime);

    // Calculate movement direction based on rotation
    float moveX = std::sin(m_rotation) * m_moveSpeed * deltaTime;
    float moveZ = std::cos(m_rotation) * m_moveSpeed * deltaTime;

    // Try to move
    Vector3 newPosition = m_position;
    newPosition.x += moveX;
    newPosition.z += moveZ;

    // Check collision with level if provided
    if (level) {
        Vector3 centerOffset(0, TANK_HEIGHT * 0.5f, 0);
        AABB testBounds = AABB::fromCenterSize(
            newPosition + centerOffset,
            TANK_WIDTH, TANK_HEIGHT, TANK_LENGTH
        );

        Vector3 pushOut;
        if (level->checkCollision(testBounds, &pushOut)) {
            // Adjust position by push-out vector
            newPosition.x += pushOut.x;
            newPosition.z += pushOut.z;

            // If stuck, generate new patrol target
            if (m_state == AIState::PATROL) {
                generateNewPatrolTarget(level);
            }
        }
    }

    m_position = newPosition;
}

void Enemy::rotateTowards(const Vector3& target, float deltaTime) {
    Vector3 toTarget = target - m_position;
    toTarget.y = 0.0f;

    float distSq = toTarget.x * toTarget.x + toTarget.z * toTarget.z;
    if (distSq < 0.01f) return;

    // Calculate desired rotation
    float desiredRotation = std::atan2(toTarget.x, toTarget.z);

    // Calculate shortest rotation difference
    float rotDiff = desiredRotation - m_rotation;

    // Normalize to [-PI, PI]
    while (rotDiff > M_PI) rotDiff -= 2.0f * M_PI;
    while (rotDiff < -M_PI) rotDiff += 2.0f * M_PI;

    // Gradually rotate towards target
    float maxRotation = m_rotateSpeed * deltaTime;
    if (std::abs(rotDiff) < maxRotation) {
        m_rotation = desiredRotation;
    } else {
        m_rotation += (rotDiff > 0 ? maxRotation : -maxRotation);
    }
}

float Enemy::getDistanceToPlayer(const Player* player) const {
    if (!player) return 9999.0f;

    Vector3 diff = player->getPosition() - m_position;
    diff.y = 0.0f;
    return diff.length();
}

void Enemy::generateNewPatrolTarget(Level* level) {
    if (!level) {
        m_patrolTarget = m_position;
        return;
    }

    // Generate random patrol target within arena
    float arenaSize = level->getArenaSize() * 0.8f;  // Stay within bounds
    float angle = (rand() % 360) * M_PI / 180.0f;
    float distance = (rand() % 100) / 100.0f * arenaSize;

    m_patrolTarget = Vector3(
        std::cos(angle) * distance,
        0.0f,
        std::sin(angle) * distance
    );
}

void Enemy::render(Renderer& renderer) const {
    if (!m_alive) return;

    // Translate to enemy position and rotate
    Matrix4 transform = Matrix4::translate(m_position) * Matrix4::rotateY(m_rotation);
    renderer.setModelMatrix(transform);

    // Tank body (rectangular base) - Red for enemies
    Color bodyColor(0.8f, 0.2f, 0.2f);  // Red
    renderer.drawWireframeCube(Vector3(0.0f, TANK_HEIGHT * 0.5f, 0.0f), TANK_WIDTH, bodyColor);

    // Tank turret (smaller cube on top)
    Color turretColor(0.9f, 0.3f, 0.3f);  // Lighter red
    renderer.drawWireframeCube(
        Vector3(0.0f, TANK_HEIGHT + TURRET_HEIGHT * 0.5f, 0.0f),
        TANK_WIDTH * 0.6f,
        turretColor
    );

    // Tank barrel (line extending forward)
    Color barrelColor(0.4f, 0.4f, 0.4f);  // Gray
    Vector3 barrelStart(0.0f, TANK_HEIGHT + TURRET_HEIGHT * 0.5f, -TANK_WIDTH * 0.3f);
    Vector3 barrelEnd(0.0f, TANK_HEIGHT + TURRET_HEIGHT * 0.5f, -TANK_WIDTH * 0.3f - BARREL_LENGTH);
    renderer.drawLine3D(barrelStart, barrelEnd, barrelColor);

    // Draw lines from barrel to turret for visual detail
    renderer.drawLine3D(barrelStart, barrelStart + Vector3(-0.1f, 0.0f, 0.0f), barrelColor);
    renderer.drawLine3D(barrelStart, barrelStart + Vector3(0.1f, 0.0f, 0.0f), barrelColor);
}

void Enemy::updateBounds() {
    Vector3 centerOffset(0, TANK_HEIGHT * 0.5f, 0);
    m_bounds = AABB::fromCenterSize(
        m_position + centerOffset,
        TANK_WIDTH, TANK_HEIGHT, TANK_LENGTH
    );
}

std::unique_ptr<Projectile> Enemy::tryFire(const Player* player, float difficultyLevel) {
    if (!m_alive || m_fireCooldown > 0.0f || !player || !player->isAlive()) {
        return nullptr;
    }

    // Only fire in ATTACK state
    if (m_state != AIState::ATTACK) {
        return nullptr;
    }

    // Reset cooldown
    m_fireCooldown = FIRE_RATE;

    // Calculate barrel position (at center height to hit player properly)
    // Use tank center height instead of barrel tip
    Vector3 barrelOffset(0.0f, TANK_HEIGHT * 0.5f, -TANK_WIDTH * 0.3f - BARREL_LENGTH);

    // Rotate barrel offset by enemy rotation
    float cosRot = std::cos(m_rotation);
    float sinRot = std::sin(m_rotation);
    Vector3 rotatedOffset(
        barrelOffset.x * cosRot - barrelOffset.z * sinRot,
        barrelOffset.y,
        barrelOffset.x * sinRot + barrelOffset.z * cosRot
    );

    Vector3 spawnPosition = m_position + rotatedOffset;

    // Direction is where the tank is facing, with inaccuracy based on difficulty
    // At difficulty 0.0 (start), max inaccuracy is 30 degrees (0.52 radians)
    // At difficulty 1.0 (max), inaccuracy is 0 degrees (perfect aim)
    float maxInaccuracy = 0.52f * (1.0f - difficultyLevel);  // 30 degrees when difficulty is 0
    float inaccuracy = ((rand() % 1000) / 1000.0f - 0.5f) * 2.0f * maxInaccuracy;  // Random offset

    float aimRotation = m_rotation + inaccuracy;
    Vector3 direction(std::sin(aimRotation), 0.0f, std::cos(aimRotation));

    return std::make_unique<Projectile>(spawnPosition, direction, Projectile::Owner::ENEMY);
}

}
