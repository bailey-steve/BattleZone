#ifndef BATTLEZONE_LEVEL_H
#define BATTLEZONE_LEVEL_H

#include <vector>
#include <memory>
#include "math/Math.h"
#include "physics/Collision.h"
#include "renderer/Renderer.h"
#include "game/Enemy.h"

namespace BattleZone {

// Forward declarations
class Player;

// An obstacle in the level
struct Obstacle {
    enum class Type {
        CUBE,
        PYRAMID
    };

    Vector3 position;
    Vector3 size;  // width, height, depth
    Type type;
    Color color;
    AABB bounds;

    Obstacle(const Vector3& pos, const Vector3& sz, Type t, const Color& col)
        : position(pos)
        , size(sz)
        , type(t)
        , color(col)
        , bounds(AABB::fromCenterSize(pos, sz.x, sz.y, sz.z))
    {}
};

class Level {
public:
    Level(float arenaSize = 50.0f);

    // Add obstacles
    void addObstacle(const Vector3& position, const Vector3& size,
                     Obstacle::Type type, const Color& color);

    // Generate random obstacles
    void generateRandomObstacles(int count);

    // Enemy management
    void spawnEnemies(int count);
    void updateEnemies(float deltaTime, const Player* player, float difficultyLevel = 1.0f);
    void renderEnemies(Renderer& renderer) const;
    bool checkEnemyHit(const AABB& bounds, int* hitEnemyIndex = nullptr);  // Returns true if hit, optionally sets index
    Enemy* getEnemy(size_t index);  // Get enemy by index
    size_t getEnemyCount() const { return m_enemies.size(); }
    size_t getAliveEnemyCount() const;

    // Rendering
    void render(Renderer& renderer) const;

    // Collision detection
    bool checkCollision(const AABB& bounds, Vector3* pushOut = nullptr) const;

    // Getters
    float getArenaSize() const { return m_arenaSize; }
    const std::vector<Obstacle>& getObstacles() const { return m_obstacles; }

private:
    float m_arenaSize;  // Size of the arena (radius)
    std::vector<Obstacle> m_obstacles;
    std::vector<std::unique_ptr<Enemy>> m_enemies;

    // Ground grid rendering parameters
    float m_gridSpacing;
    Color m_gridColor;
    Color m_boundaryColor;

    void renderGroundGrid(Renderer& renderer) const;
    void renderBoundaries(Renderer& renderer) const;
};

}

#endif // BATTLEZONE_LEVEL_H
