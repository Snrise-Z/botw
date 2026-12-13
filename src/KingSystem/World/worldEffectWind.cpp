#include "KingSystem/World/worldEffectWind.h"

#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace ksys::world {

EffectWind::EffectWind() = default;

EffectWind::~EffectWind() {
    if (mRigidBody) {
        if (mRigidBody->isAddedToWorld())
            mRigidBody->removeFromWorldImmediately();
        delete mRigidBody;
        mRigidBody = nullptr;
    }
}

}  // namespace ksys::world
