#include "game/Projectile.h"
#include "renderer/Renderer.h"

namespace BattleZone {

Projectile::Projectile(const Vector3& position, const Vector3& direction, Owner owner)
    : m_position(position)
    , m_velocity(direction.normalized() * PROJECTILE_SPEED)
    , m_owner(owner)
    , m_alive(true)
    , m_distanceTraveled(0.0f)
{
    updateBounds();
}

void Projectile::update(float deltaTime) {
    if (!m_alive) return;

    // Update position
    Vector3 movement = m_velocity * deltaTime;
    m_position = m_position + movement;
    m_distanceTraveled += movement.length();

    // Check if projectile has traveled too far
    if (m_distanceTraveled > PROJECTILE_MAX_DISTANCE) {
        m_alive = false;
    }

    updateBounds();
}

void Projectile::render(Renderer& renderer) const {
    if (!m_alive) return;

    // Draw projectile as a small cube or line
    Color color = (m_owner == Owner::PLAYER) ? Color(0.0f, 1.0f, 0.0f) : Color(1.0f, 0.0f, 0.0f);

    // Draw as a bright point with a trail
    Matrix4 transform = Matrix4::translate(m_position);
    renderer.setModelMatrix(transform);
    renderer.drawWireframeCube(Vector3(0, 0, 0), PROJECTILE_SIZE, color);

    // Draw velocity trail for visual effect
    Vector3 trailEnd = m_position - m_velocity.normalized() * 0.5f;
    renderer.setModelMatrix(Matrix4());
    renderer.drawLine3D(m_position, trailEnd, color);
}

void Projectile::updateBounds() {
    m_bounds = AABB::fromCenterSize(
        m_position,
        PROJECTILE_SIZE, PROJECTILE_SIZE, PROJECTILE_SIZE
    );
}

}
