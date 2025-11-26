#include "core/Camera.h"
#include <cmath>

namespace BattleZone {

Camera::Camera()
    : m_position(0.0f, 0.0f, 5.0f)
    , m_target(0.0f, 0.0f, 0.0f)
    , m_up(0.0f, 1.0f, 0.0f)
    , m_yaw(0.0f)
    , m_pitch(0.0f)
{
}

Camera::Camera(const Vector3& position, const Vector3& target, const Vector3& up)
    : m_position(position)
    , m_target(target)
    , m_up(up)
    , m_yaw(0.0f)
    , m_pitch(0.0f)
{
    // Calculate initial yaw and pitch from position and target
    Vector3 direction = (target - position).normalized();
    m_yaw = std::atan2(direction.x, direction.z);
    m_pitch = std::asin(-direction.y);
}

Matrix4 Camera::getViewMatrix() const {
    return Matrix4::lookAt(m_position, m_target, m_up);
}

void Camera::setPosition(const Vector3& position) {
    m_position = position;
    updateTarget();
}

void Camera::setTarget(const Vector3& target) {
    m_target = target;
}

void Camera::setUp(const Vector3& up) {
    m_up = up;
}

void Camera::lookAt(const Vector3& position, const Vector3& target, const Vector3& up) {
    m_position = position;
    m_target = target;
    m_up = up;

    // Update yaw and pitch
    Vector3 direction = (target - position).normalized();
    m_yaw = std::atan2(direction.x, direction.z);
    m_pitch = std::asin(-direction.y);
}

void Camera::move(const Vector3& offset) {
    m_position = m_position + offset;
    m_target = m_target + offset;
}

void Camera::moveForward(float distance) {
    Vector3 forward = getForwardVector();
    move(forward * distance);
}

void Camera::moveRight(float distance) {
    Vector3 right = getRightVector();
    move(right * distance);
}

void Camera::moveUp(float distance) {
    move(m_up * distance);
}

void Camera::moveForwardGroundPlane(float distance) {
    // Move forward but only on XZ plane (keep Y constant)
    float savedY = m_position.y;
    Vector3 forward = getForwardVector();
    forward.y = 0.0f;  // Project onto ground plane
    forward = forward.normalized();
    move(forward * distance);
    m_position.y = savedY;
    m_target.y = savedY + std::sin(m_pitch);
}

void Camera::strafeRight(float distance) {
    // Strafe right on XZ plane (keep Y constant)
    float savedY = m_position.y;
    Vector3 right = getRightVector();
    right.y = 0.0f;  // Project onto ground plane
    right = right.normalized();
    move(right * distance);
    m_position.y = savedY;
    m_target.y = savedY + std::sin(m_pitch);
}

void Camera::rotateYaw(float angleRadians) {
    m_yaw += angleRadians;
    updateTarget();
}

void Camera::rotatePitch(float angleRadians) {
    m_pitch += angleRadians;

    // Clamp pitch to avoid flipping
    const float maxPitch = PI / 2.0f - 0.01f;
    if (m_pitch > maxPitch) m_pitch = maxPitch;
    if (m_pitch < -maxPitch) m_pitch = -maxPitch;

    updateTarget();
}

void Camera::updateTarget() {
    // Calculate new target based on yaw and pitch
    float cosY = std::cos(m_yaw);
    float sinY = std::sin(m_yaw);
    float cosP = std::cos(m_pitch);
    float sinP = std::sin(m_pitch);

    Vector3 direction(
        sinY * cosP,
        -sinP,
        cosY * cosP
    );

    m_target = m_position + direction;
}

Vector3 Camera::getForwardVector() const {
    return (m_target - m_position).normalized();
}

Vector3 Camera::getRightVector() const {
    Vector3 forward = getForwardVector();
    return forward.cross(m_up).normalized();
}

}
