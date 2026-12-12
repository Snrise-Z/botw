#pragma once

#include "KingSystem/Physics/System/physCollisionInfo.h"

namespace uking::act {

/// Points at one of the colliding bodies tracked by a collision info and keeps the collision
/// info locked for as long as the iterator is alive. Copying an iterator locks the info again.
class CollisionBodyIterator {
public:
    CollisionBodyIterator() = default;
    CollisionBodyIterator(ksys::phys::CollisionInfo* info, ksys::phys::CollidingBodies* body)
        : info(info), body(body) {
        if (info)
            info->lock();
    }
    CollisionBodyIterator(const CollisionBodyIterator& other) : info(other.info), body(other.body) {
        if (info)
            info->lock();
    }
    CollisionBodyIterator& operator=(const CollisionBodyIterator&) = delete;
    ~CollisionBodyIterator() {
        if (info)
            info->unlock();
    }

    ksys::phys::CollisionInfo* info = nullptr;
    ksys::phys::CollidingBodies* body = nullptr;
};

}  // namespace uking::act
