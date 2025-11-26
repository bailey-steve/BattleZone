#include <iostream>
#include <SDL2/SDL.h>
#include "core/Window.h"
#include "core/Camera.h"
#include "core/Input.h"
#include "renderer/Renderer.h"
#include "game/Player.h"
#include "game/Level.h"
#include "game/GameState.h"

const int WINDOW_WIDTH = 800;
const int WINDOW_HEIGHT = 600;
const int TARGET_FPS = 60;
const int FRAME_DELAY = 1000 / TARGET_FPS;

int main() {
    using namespace BattleZone;

    // Create window and renderer
    Window window("BattleZone - Milestone 6: Shooting Mechanics", WINDOW_WIDTH, WINDOW_HEIGHT);
    if (!window.init()) {
        std::cerr << "Failed to initialize window!" << std::endl;
        return 1;
    }

    Renderer renderer;
    renderer.init3D(WINDOW_WIDTH, WINDOW_HEIGHT, 60.0f);

    // Create input handler and player
    Input input;
    Player player(Vector3(0.0f, 0.0f, 5.0f));

    // Create level with terrain and obstacles
    Level level(50.0f);  // 50 unit radius arena
    level.generateRandomObstacles(15);
    level.spawnEnemies(5);  // Spawn 5 enemy tanks

    // Create game state
    GameState gameState;

    std::cout << "BattleZone - Milestone 6: Shooting Mechanics" << std::endl;
    std::cout << "Controls:" << std::endl;
    std::cout << "  W/Up Arrow    - Move forward" << std::endl;
    std::cout << "  S/Down Arrow  - Move backward" << std::endl;
    std::cout << "  A/Left Arrow  - Rotate left" << std::endl;
    std::cout << "  D/Right Arrow - Rotate right" << std::endl;
    std::cout << "  SPACE         - Fire" << std::endl;
    std::cout << "  ESC           - Exit" << std::endl;
    std::cout << "  M             - Toggle mouse capture" << std::endl;
    std::cout << std::endl;
    std::cout << "Features:" << std::endl;
    std::cout << "  - Ground grid with 5-unit spacing" << std::endl;
    std::cout << "  - Red arena boundaries (50-unit radius)" << std::endl;
    std::cout << "  - 15 random obstacles with collision detection" << std::endl;
    std::cout << "  - 5 enemy tanks with AI (patrol, chase, and attack)" << std::endl;
    std::cout << "  - Projectile system with hit detection" << std::endl;
    std::cout << "  - Scoring system (100 points per enemy)" << std::endl;
    std::cout << "  - Progressive difficulty (enemies get smarter over 60 seconds)" << std::endl;
    std::cout << std::endl;
    std::cout << "Objective: Destroy all 5 enemy tanks!" << std::endl;
    std::cout << std::endl;
    std::cout << "Difficulty Progression:" << std::endl;
    std::cout << "  - Enemies start slow (1.5 units/sec) and inaccurate (30° spread)" << std::endl;
    std::cout << "  - After 60 seconds: Fast (3.0 units/sec) and accurate (perfect aim)" << std::endl;

    Uint32 frameStart;
    Uint32 lastFrameTime = SDL_GetTicks();
    int frameCount = 0;

    // Game loop
    while (!window.shouldClose()) {
        frameStart = SDL_GetTicks();
        float deltaTime = (frameStart - lastFrameTime) / 1000.0f;
        lastFrameTime = frameStart;

        // Clamp delta time to avoid huge jumps
        if (deltaTime > 0.1f) deltaTime = 0.1f;

        // Update input state
        input.update();

        // Handle events
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            input.processEvent(event);

            if (event.type == SDL_QUIT) {
                window.setShouldClose(true);
            }
            else if (event.type == SDL_KEYDOWN) {
                if (event.key.keysym.sym == SDLK_ESCAPE) {
                    window.setShouldClose(true);
                }
                else if (event.key.keysym.sym == SDLK_m) {
                    // Toggle mouse capture
                    input.setMouseCaptured(!input.isMouseCaptured());
                    std::cout << "Mouse capture: " << (input.isMouseCaptured() ? "ON" : "OFF") << std::endl;
                }
                else if (event.key.keysym.sym == SDLK_SPACE) {
                    // Player fires
                    auto projectile = player.tryFire();
                    if (projectile) {
                        gameState.addProjectile(std::move(projectile));
                    }
                }
            }
        }

        // Update player (with collision checking)
        player.update(input, deltaTime, &level);

        // Get current difficulty level (0.0 = easiest at start, 1.0 = hardest)
        float difficulty = gameState.getDifficultyLevel();

        // Update enemies (with difficulty-based stats)
        level.updateEnemies(deltaTime, &player, difficulty);

        // Enemies try to fire (with difficulty-based accuracy)
        for (size_t i = 0; i < level.getEnemyCount(); ++i) {
            Enemy* enemy = level.getEnemy(i);
            if (enemy && enemy->isAlive()) {
                auto projectile = enemy->tryFire(&player, difficulty);
                if (projectile) {
                    gameState.addProjectile(std::move(projectile));
                }
            }
        }

        // Update game state (projectiles, hit detection, etc.)
        gameState.update(deltaTime, &player, &level);

        // Clear screen
        renderer.clear();

        // Set view matrix from player's camera
        renderer.setViewMatrix(player.getCamera().getViewMatrix());

        // Render the level (ground grid, boundaries, and obstacles)
        level.render(renderer);

        // Render enemies
        level.renderEnemies(renderer);

        // Render projectiles
        gameState.renderProjectiles(renderer);

        // Note: Player tank is not rendered in first-person view
        // Uncomment the line below to see the tank from a third-person perspective
        // player.render(renderer);

        // Present
        renderer.present();
        window.swapBuffers();

        // Frame rate control
        int frameTime = SDL_GetTicks() - frameStart;
        if (frameTime < FRAME_DELAY) {
            SDL_Delay(FRAME_DELAY - frameTime);
        }

        frameCount++;

        // Check for game over
        if (gameState.getState() != GameState::State::PLAYING) {
            if (gameState.getState() == GameState::State::GAME_OVER_WIN) {
                std::cout << std::endl;
                std::cout << "==================================" << std::endl;
                std::cout << "       VICTORY!" << std::endl;
                std::cout << "==================================" << std::endl;
                std::cout << "All enemies destroyed!" << std::endl;
                std::cout << "Final Score: " << gameState.getScore() << std::endl;
                std::cout << "Enemies Destroyed: " << gameState.getEnemiesDestroyed() << std::endl;
                std::cout << "==================================" << std::endl;
            } else if (gameState.getState() == GameState::State::GAME_OVER_LOSE) {
                std::cout << std::endl;
                std::cout << "==================================" << std::endl;
                std::cout << "       GAME OVER" << std::endl;
                std::cout << "==================================" << std::endl;
                std::cout << "Your tank was destroyed!" << std::endl;
                std::cout << "Final Score: " << gameState.getScore() << std::endl;
                std::cout << "Enemies Destroyed: " << gameState.getEnemiesDestroyed() << "/" << level.getEnemyCount() << std::endl;
                std::cout << "==================================" << std::endl;
            }
            SDL_Delay(3000);  // Wait 3 seconds before closing
            window.setShouldClose(true);
        }
    }

    std::cout << "Total frames rendered: " << frameCount << std::endl;
    std::cout << "Shutting down..." << std::endl;

    return 0;
}