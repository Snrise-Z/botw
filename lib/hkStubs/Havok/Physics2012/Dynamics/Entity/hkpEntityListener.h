#pragma once

#include <Havok/Physics2012/Dynamics/Entity/hkpEntity.h>

class hkpEntityListener {
public:
    virtual ~hkpEntityListener() = default;

    virtual void entityAddedCallback(hkpEntity* entity) {}
    virtual void entityRemovedCallback(hkpEntity* entity) {}
    virtual void entityShapeSetCallback(hkpEntity* entity) {
        if (entity->isAddedToWorld()) {
            entityRemovedCallback(entity);
            entityAddedCallback(entity);
        }
    }
    virtual void entitySetMotionTypeCallback(hkpEntity* entity) {}
    virtual void entityDeletedCallback(hkpEntity* entity) {}
};
