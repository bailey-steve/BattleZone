#ifndef BATTLEZONE_COLLISION_H
#define BATTLEZONE_COLLISION_H

#include "math/Math.h"

namespace BattleZone {

// Axis-Aligned Bounding Box for collision detection
struct AABB {
    Vector3 min;  // Minimum corner
    Vector3 max;  // Maximum corner

    AABB() : min(0, 0, 0), max(0, 0, 0) {}

    AABB(const Vector3& minCorner, const Vector3& maxCorner)
        : min(minCorner), max(maxCorner)
    {}

    // Create AABB from center and size
    static AABB fromCenterSize(const Vector3& center, float width, float height, float depth) {
        Vector3 halfExtents(width * 0.5f, height * 0.5f, depth * 0.5f);
        Vector3 minCorner(center.x - halfExtents.x, center.y - halfExtents.y, center.z - halfExtents.z);
        Vector3 maxCorner(center.x + halfExtents.x, center.y + halfExtents.y, center.z + halfExtents.z);
        return AABB(minCorner, maxCorner);
    }

    // Check if this AABB intersects another
    bool intersects(const AABB& other) const {
        return (min.x <= other.max.x && max.x >= other.min.x) &&
               (min.y <= other.max.y && max.y >= other.min.y) &&
               (min.z <= other.max.z && max.z >= other.min.z);
    }

    // Check if a point is inside the AABB
    bool contains(const Vector3& point) const {
        return (point.x >= min.x && point.x <= max.x) &&
               (point.y >= min.y && point.y <= max.y) &&
               (point.z >= min.z && point.z <= max.z);
    }

    // Get center of AABB
    Vector3 getCenter() const {
        return Vector3(
            (min.x + max.x) * 0.5f,
            (min.y + max.y) * 0.5f,
            (min.z + max.z) * 0.5f
        );
    }

    // Get half-extents (half-size in each dimension)
    Vector3 getHalfExtents() const {
        return Vector3(
            (max.x - min.x) * 0.5f,
            (max.y - min.y) * 0.5f,
            (max.z - min.z) * 0.5f
        );
    }
};

}

#endif // BATTLEZONE_COLLISION_H
