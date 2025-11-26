#ifndef BATTLEZONE_GAMESTATE_H
#define BATTLEZONE_GAMESTATE_H

#include <vector>
#include <memory>
#include "game/Projectile.h"

namespace BattleZone {

// Forward declarations
class Player;
class Level;
class Renderer;

class GameState {
public:
    enum class State {
        PLAYING,
        GAME_OVER_WIN,
        GAME_OVER_LOSE
    };

    GameState();

    // Update game state
    void update(float deltaTime, Player* player, Level* level);

    // Render projectiles
    void renderProjectiles(Renderer& renderer) const;

    // Add projectile
    void addProjectile(std::unique_ptr<Projectile> projectile);

    // Getters
    State getState() const { return m_state; }
    int getScore() const { return m_score; }
    int getEnemiesDestroyed() const { return m_enemiesDestroyed; }
    float getGameTime() const { return m_gameTime; }
    float getDifficultyLevel() const;  // Returns 0.0 (easiest) to 1.0 (hardest)

    // Reset game state
    void reset();

private:
    std::vector<std::unique_ptr<Projectile>> m_projectiles;
    State m_state;
    int m_score;
    int m_enemiesDestroyed;
    float m_gameTime;

    // Difficulty progression settings
    static constexpr float DIFFICULTY_RAMP_TIME = 60.0f;  // Reach max difficulty after 60 seconds

    // Hit detection
    void checkProjectileHits(Player* player, Level* level);
    void cleanupDeadProjectiles();
};

}

#endif // BATTLEZONE_GAMESTATE_H
