#ifndef BATTLEZONE_CAMERA_H
#define BATTLEZONE_CAMERA_H

#include "math/Math.h"

namespace BattleZone {

class Camera {
public:
    Camera();
    Camera(const Vector3& position, const Vector3& target, const Vector3& up = Vector3(0.0f, 1.0f, 0.0f));

    // Getters
    const Vector3& getPosition() const { return m_position; }
    const Vector3& getTarget() const { return m_target; }
    const Vector3& getUp() const { return m_up; }
    Matrix4 getViewMatrix() const;

    // Setters
    void setPosition(const Vector3& position);
    void setTarget(const Vector3& target);
    void setUp(const Vector3& up);
    void lookAt(const Vector3& position, const Vector3& target, const Vector3& up = Vector3(0.0f, 1.0f, 0.0f));

    // Movement
    void move(const Vector3& offset);
    void moveForward(float distance);
    void moveRight(float distance);
    void moveUp(float distance);

    // Movement on ground plane (Y stays constant, for tank-like movement)
    void moveForwardGroundPlane(float distance);
    void strafeRight(float distance);

    // Rotation
    void rotateYaw(float angleRadians);    // Left/right
    void rotatePitch(float angleRadians);  // Up/down

    // Getters for direction vectors
    float getYaw() const { return m_yaw; }
    float getPitch() const { return m_pitch; }

private:
    Vector3 m_position;
    Vector3 m_target;
    Vector3 m_up;

    void updateTarget();
    Vector3 getForwardVector() const;
    Vector3 getRightVector() const;

    float m_yaw;    // Rotation around Y axis
    float m_pitch;  // Rotation around X axis
};

}

#endif // BATTLEZONE_CAMERA_H
