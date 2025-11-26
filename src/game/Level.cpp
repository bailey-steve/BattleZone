#include "game/Level.h"
#include "game/Enemy.h"
#include "game/Player.h"
#include <cstdlib>
#include <ctime>
#include <cmath>

namespace BattleZone {

Level::Level(float arenaSize)
    : m_arenaSize(arenaSize)
    , m_gridSpacing(5.0f)
    , m_gridColor(0.2f, 0.2f, 0.2f)
    , m_boundaryColor(1.0f, 0.0f, 0.0f)
{
    // Seed random number generator
    static bool seeded = false;
    if (!seeded) {
        std::srand(static_cast<unsigned>(std::time(nullptr)));
        seeded = true;
    }
}

void Level::addObstacle(const Vector3& position, const Vector3& size,
                        Obstacle::Type type, const Color& color) {
    m_obstacles.emplace_back(position, size, type, color);
}

void Level::generateRandomObstacles(int count) {
    for (int i = 0; i < count; ++i) {
        // Random position within arena (but not too close to center where player spawns)
        float angle = (std::rand() % 360) * PI / 180.0f;
        float distance = 10.0f + (std::rand() % static_cast<int>(m_arenaSize - 15.0f));
        float x = std::cos(angle) * distance;
        float z = std::sin(angle) * distance;

        // Random size
        float width = 1.5f + (std::rand() % 20) * 0.1f;  // 1.5 to 3.5
        float height = 1.0f + (std::rand() % 20) * 0.1f; // 1.0 to 3.0
        float depth = width;

        // Random type
        Obstacle::Type type = (std::rand() % 2 == 0) ? Obstacle::Type::CUBE : Obstacle::Type::PYRAMID;

        // Random color (keep it visible)
        float r = 0.3f + (std::rand() % 7) * 0.1f;  // 0.3 to 0.9
        float g = 0.3f + (std::rand() % 7) * 0.1f;
        float b = 0.3f + (std::rand() % 7) * 0.1f;

        Vector3 position(x, height * 0.5f, z);
        Vector3 size(width, height, depth);
        addObstacle(position, size, type, Color(r, g, b));
    }
}

void Level::render(Renderer& renderer) const {
    // Render ground grid
    renderGroundGrid(renderer);

    // Render boundaries
    renderBoundaries(renderer);

    // Render obstacles
    for (const auto& obstacle : m_obstacles) {
        renderer.setModelMatrix(Matrix4::translate(obstacle.position));

        if (obstacle.type == Obstacle::Type::CUBE) {
            renderer.drawWireframeCube(Vector3(0, 0, 0), obstacle.size.x, obstacle.color);
        } else {
            renderer.drawWireframePyramid(Vector3(0, 0, 0), obstacle.size.x, obstacle.color);
        }
    }
}

void Level::renderGroundGrid(Renderer& renderer) const {
    renderer.setModelMatrix(Matrix4());

    // Draw grid lines on the ground
    int gridCount = static_cast<int>(m_arenaSize / m_gridSpacing);

    for (int i = -gridCount; i <= gridCount; ++i) {
        float pos = i * m_gridSpacing;

        // Lines parallel to X axis
        renderer.drawLine3D(
            Vector3(-m_arenaSize, 0, pos),
            Vector3(m_arenaSize, 0, pos),
            m_gridColor
        );

        // Lines parallel to Z axis
        renderer.drawLine3D(
            Vector3(pos, 0, -m_arenaSize),
            Vector3(pos, 0, m_arenaSize),
            m_gridColor
        );
    }
}

void Level::renderBoundaries(Renderer& renderer) const {
    renderer.setModelMatrix(Matrix4());

    float wallHeight = 3.0f;
    float y = wallHeight * 0.5f;

    // Draw four walls around the arena
    // North wall (negative Z)
    for (float x = -m_arenaSize; x < m_arenaSize; x += 5.0f) {
        renderer.drawLine3D(
            Vector3(x, 0, -m_arenaSize),
            Vector3(x, wallHeight, -m_arenaSize),
            m_boundaryColor
        );
    }

    // South wall (positive Z)
    for (float x = -m_arenaSize; x < m_arenaSize; x += 5.0f) {
        renderer.drawLine3D(
            Vector3(x, 0, m_arenaSize),
            Vector3(x, wallHeight, m_arenaSize),
            m_boundaryColor
        );
    }

    // West wall (negative X)
    for (float z = -m_arenaSize; z < m_arenaSize; z += 5.0f) {
        renderer.drawLine3D(
            Vector3(-m_arenaSize, 0, z),
            Vector3(-m_arenaSize, wallHeight, z),
            m_boundaryColor
        );
    }

    // East wall (positive X)
    for (float z = -m_arenaSize; z < m_arenaSize; z += 5.0f) {
        renderer.drawLine3D(
            Vector3(m_arenaSize, 0, z),
            Vector3(m_arenaSize, wallHeight, z),
            m_boundaryColor
        );
    }

    // Draw top horizontal lines
    renderer.drawLine3D(
        Vector3(-m_arenaSize, wallHeight, -m_arenaSize),
        Vector3(m_arenaSize, wallHeight, -m_arenaSize),
        m_boundaryColor
    );
    renderer.drawLine3D(
        Vector3(-m_arenaSize, wallHeight, m_arenaSize),
        Vector3(m_arenaSize, wallHeight, m_arenaSize),
        m_boundaryColor
    );
    renderer.drawLine3D(
        Vector3(-m_arenaSize, wallHeight, -m_arenaSize),
        Vector3(-m_arenaSize, wallHeight, m_arenaSize),
        m_boundaryColor
    );
    renderer.drawLine3D(
        Vector3(m_arenaSize, wallHeight, -m_arenaSize),
        Vector3(m_arenaSize, wallHeight, m_arenaSize),
        m_boundaryColor
    );
}

bool Level::checkCollision(const AABB& bounds, Vector3* pushOut) const {
    bool collided = false;

    // Check arena boundaries
    Vector3 center = bounds.getCenter();
    Vector3 halfExtents = bounds.getHalfExtents();

    if (pushOut) {
        *pushOut = Vector3(0, 0, 0);
    }

    // Check X boundaries
    if (center.x - halfExtents.x < -m_arenaSize) {
        collided = true;
        if (pushOut) pushOut->x = -m_arenaSize - (center.x - halfExtents.x);
    }
    if (center.x + halfExtents.x > m_arenaSize) {
        collided = true;
        if (pushOut) pushOut->x = m_arenaSize - (center.x + halfExtents.x);
    }

    // Check Z boundaries
    if (center.z - halfExtents.z < -m_arenaSize) {
        collided = true;
        if (pushOut) pushOut->z = -m_arenaSize - (center.z - halfExtents.z);
    }
    if (center.z + halfExtents.z > m_arenaSize) {
        collided = true;
        if (pushOut) pushOut->z = m_arenaSize - (center.z + halfExtents.z);
    }

    // Check obstacles
    for (const auto& obstacle : m_obstacles) {
        if (bounds.intersects(obstacle.bounds)) {
            collided = true;

            if (pushOut) {
                // Calculate push-out vector (simple approach - push out on the axis with least penetration)
                Vector3 centerDiff = center - obstacle.bounds.getCenter();
                Vector3 totalHalfExtents = halfExtents + obstacle.bounds.getHalfExtents();

                float overlapX = totalHalfExtents.x - std::abs(centerDiff.x);
                float overlapZ = totalHalfExtents.z - std::abs(centerDiff.z);

                if (overlapX < overlapZ) {
                    // Push out on X axis
                    pushOut->x += (centerDiff.x > 0) ? overlapX : -overlapX;
                } else {
                    // Push out on Z axis
                    pushOut->z += (centerDiff.z > 0) ? overlapZ : -overlapZ;
                }
            }
        }
    }

    return collided;
}

void Level::spawnEnemies(int count) {
    for (int i = 0; i < count; ++i) {
        // Spawn enemies around the arena, not too close to center
        float angle = (std::rand() % 360) * PI / 180.0f;
        float distance = 20.0f + (std::rand() % static_cast<int>(m_arenaSize - 25.0f));
        float x = std::cos(angle) * distance;
        float z = std::sin(angle) * distance;

        Vector3 spawnPosition(x, 0.0f, z);
        m_enemies.push_back(std::make_unique<Enemy>(spawnPosition));
    }
}

void Level::updateEnemies(float deltaTime, const Player* player, float difficultyLevel) {
    for (auto& enemy : m_enemies) {
        if (enemy && enemy->isAlive()) {
            enemy->update(deltaTime, player, this, difficultyLevel);
        }
    }
}

void Level::renderEnemies(Renderer& renderer) const {
    for (const auto& enemy : m_enemies) {
        if (enemy && enemy->isAlive()) {
            enemy->render(renderer);
        }
    }
}

size_t Level::getAliveEnemyCount() const {
    size_t count = 0;
    for (const auto& enemy : m_enemies) {
        if (enemy && enemy->isAlive()) {
            count++;
        }
    }
    return count;
}

bool Level::checkEnemyHit(const AABB& bounds, int* hitEnemyIndex) {
    for (size_t i = 0; i < m_enemies.size(); ++i) {
        if (m_enemies[i] && m_enemies[i]->isAlive()) {
            if (bounds.intersects(m_enemies[i]->getBounds())) {
                if (hitEnemyIndex) {
                    *hitEnemyIndex = static_cast<int>(i);
                }
                return true;
            }
        }
    }
    return false;
}

Enemy* Level::getEnemy(size_t index) {
    if (index < m_enemies.size()) {
        return m_enemies[index].get();
    }
    return nullptr;
}

}
