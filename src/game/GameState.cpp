#include "game/GameState.h"
#include "game/Player.h"
#include "game/Level.h"
#include "game/Enemy.h"
#include "renderer/Renderer.h"
#include <algorithm>

namespace BattleZone {

GameState::GameState()
    : m_state(State::PLAYING)
    , m_score(0)
    , m_enemiesDestroyed(0)
    , m_gameTime(0.0f)
{
}

void GameState::update(float deltaTime, Player* player, Level* level) {
    // Track game time for difficulty progression
    m_gameTime += deltaTime;

    // Update all projectiles
    for (auto& projectile : m_projectiles) {
        if (projectile && projectile->isAlive()) {
            projectile->update(deltaTime);
        }
    }

    // Check for hits
    checkProjectileHits(player, level);

    // Remove dead projectiles
    cleanupDeadProjectiles();

    // Check win/lose conditions
    if (player && !player->isAlive()) {
        m_state = State::GAME_OVER_LOSE;
    } else if (level && level->getAliveEnemyCount() == 0 && level->getEnemyCount() > 0) {
        m_state = State::GAME_OVER_WIN;
    }
}

void GameState::renderProjectiles(Renderer& renderer) const {
    for (const auto& projectile : m_projectiles) {
        if (projectile && projectile->isAlive()) {
            projectile->render(renderer);
        }
    }
}

void GameState::addProjectile(std::unique_ptr<Projectile> projectile) {
    if (projectile) {
        m_projectiles.push_back(std::move(projectile));
    }
}

void GameState::checkProjectileHits(Player* player, Level* level) {
    if (!player || !level) return;

    for (auto& projectile : m_projectiles) {
        if (!projectile || !projectile->isAlive()) continue;

        AABB projectileBounds = projectile->getBounds();

        // Check hit on player (from enemy projectiles)
        if (projectile->getOwner() == Projectile::Owner::ENEMY) {
            if (player->isAlive() && projectileBounds.intersects(player->getBounds())) {
                player->setAlive(false);
                projectile->setAlive(false);
            }
        }
        // Check hit on enemies (from player projectiles)
        else if (projectile->getOwner() == Projectile::Owner::PLAYER) {
            int hitEnemyIndex = -1;
            if (level->checkEnemyHit(projectileBounds, &hitEnemyIndex)) {
                Enemy* enemy = level->getEnemy(hitEnemyIndex);
                if (enemy && enemy->isAlive()) {
                    enemy->setAlive(false);
                    projectile->setAlive(false);
                    m_score += 100;  // Award points for destroying enemy
                    m_enemiesDestroyed++;
                }
            }
        }

        // Check collision with obstacles/boundaries
        Vector3 pushOut;
        if (level->checkCollision(projectileBounds, &pushOut)) {
            projectile->setAlive(false);
        }
    }
}

void GameState::cleanupDeadProjectiles() {
    m_projectiles.erase(
        std::remove_if(m_projectiles.begin(), m_projectiles.end(),
            [](const std::unique_ptr<Projectile>& p) {
                return !p || !p->isAlive();
            }),
        m_projectiles.end()
    );
}

void GameState::reset() {
    m_projectiles.clear();
    m_state = State::PLAYING;
    m_score = 0;
    m_enemiesDestroyed = 0;
    m_gameTime = 0.0f;
}

float GameState::getDifficultyLevel() const {
    // Returns 0.0 at start, gradually ramping to 1.0 over DIFFICULTY_RAMP_TIME seconds
    float difficulty = m_gameTime / DIFFICULTY_RAMP_TIME;
    if (difficulty > 1.0f) difficulty = 1.0f;
    return difficulty;
}

}
