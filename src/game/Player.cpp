#include "game/Player.h"
#include "game/Level.h"
#include "game/Projectile.h"
#include "renderer/Renderer.h"
#include <cmath>

namespace BattleZone {

Player::Player(const Vector3& startPosition)
    : m_position(startPosition)
    , m_rotation(0.0f)
    , m_alive(true)
    , m_moveSpeed(5.0f)
    , m_rotateSpeed(2.0f)
    , m_mouseSensitivity(0.002f)
    , m_camera(startPosition, startPosition + Vector3(0.0f, 0.0f, -1.0f))
    , m_fireCooldown(0.0f)
{
    updateCameraPosition();
    updateBounds();
}

void Player::update(const Input& input, float deltaTime, Level* level) {
    if (!m_alive) return;

    // Update fire cooldown
    if (m_fireCooldown > 0.0f) {
        m_fireCooldown -= deltaTime;
    }

    // Rotation control (A/D keys or Left/Right arrows)
    float rotationDelta = 0.0f;
    if (input.isKeyPressed(SDLK_a) || input.isKeyPressed(SDLK_LEFT)) {
        rotationDelta += m_rotateSpeed * deltaTime;
    }
    if (input.isKeyPressed(SDLK_d) || input.isKeyPressed(SDLK_RIGHT)) {
        rotationDelta -= m_rotateSpeed * deltaTime;
    }

    // Mouse rotation if captured
    if (input.isMouseCaptured()) {
        int dx, dy;
        input.getMouseDelta(dx, dy);
        rotationDelta -= dx * m_mouseSensitivity;
    }

    m_rotation += rotationDelta;

    // Forward/backward movement (W/S keys or Up/Down arrows)
    float moveDelta = 0.0f;
    if (input.isKeyPressed(SDLK_w) || input.isKeyPressed(SDLK_UP)) {
        moveDelta += m_moveSpeed * deltaTime;
    }
    if (input.isKeyPressed(SDLK_s) || input.isKeyPressed(SDLK_DOWN)) {
        moveDelta -= m_moveSpeed * deltaTime;
    }

    // Calculate movement direction based on rotation
    float moveX = std::sin(m_rotation) * moveDelta;
    float moveZ = std::cos(m_rotation) * moveDelta;

    // Try to move
    Vector3 newPosition = m_position;
    newPosition.x += moveX;
    newPosition.z += moveZ;

    // Check collision with level if provided
    if (level) {
        // Create temporary bounds at new position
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
        }
    }

    m_position = newPosition;

    // Update bounds and camera
    updateBounds();
    updateCameraPosition();
}

void Player::updateCameraPosition() {
    // Position camera at player's eye level
    Vector3 cameraPos = m_position;
    cameraPos.y += TANK_HEIGHT * 0.7f;  // Eye level

    // Calculate look-at target based on player rotation
    Vector3 target = cameraPos;
    target.x += std::sin(m_rotation);
    target.z += std::cos(m_rotation);

    m_camera.lookAt(cameraPos, target, Vector3(0.0f, 1.0f, 0.0f));
}

void Player::render(Renderer& renderer) const {
    // Save current model matrix
    Matrix4 originalModel;

    // Translate to player position and rotate
    Matrix4 transform = Matrix4::translate(m_position) * Matrix4::rotateY(m_rotation);
    renderer.setModelMatrix(transform);

    // Tank body (rectangular base)
    Color bodyColor(0.2f, 0.6f, 0.2f);  // Green
    renderer.drawWireframeCube(Vector3(0.0f, TANK_HEIGHT * 0.5f, 0.0f), TANK_WIDTH, bodyColor);

    // Tank turret (smaller cube on top)
    Color turretColor(0.3f, 0.7f, 0.3f);  // Lighter green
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

void Player::updateBounds() {
    // Update collision bounds centered on player position
    Vector3 centerOffset(0, TANK_HEIGHT * 0.5f, 0);
    m_bounds = AABB::fromCenterSize(
        m_position + centerOffset,
        TANK_WIDTH, TANK_HEIGHT, TANK_LENGTH
    );
}

std::unique_ptr<Projectile> Player::tryFire() {
    if (!m_alive || m_fireCooldown > 0.0f) {
        return nullptr;
    }

    // Reset cooldown
    m_fireCooldown = FIRE_RATE;

    // Calculate barrel position (at center height to hit enemies properly)
    // Use tank center height instead of barrel tip
    Vector3 barrelOffset(0.0f, TANK_HEIGHT * 0.5f, -TANK_WIDTH * 0.3f - BARREL_LENGTH);

    // Rotate barrel offset by player rotation
    float cosRot = std::cos(m_rotation);
    float sinRot = std::sin(m_rotation);
    Vector3 rotatedOffset(
        barrelOffset.x * cosRot - barrelOffset.z * sinRot,
        barrelOffset.y,
        barrelOffset.x * sinRot + barrelOffset.z * cosRot
    );

    Vector3 spawnPosition = m_position + rotatedOffset;

    // Direction is where the tank is facing
    Vector3 direction(std::sin(m_rotation), 0.0f, std::cos(m_rotation));

    return std::make_unique<Projectile>(spawnPosition, direction, Projectile::Owner::PLAYER);
}

}
