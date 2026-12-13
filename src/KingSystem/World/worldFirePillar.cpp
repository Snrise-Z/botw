#include "KingSystem/World/worldFirePillar.h"

#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace ksys::world {

FirePillar::FirePillar() {}

FirePillar::~FirePillar() {
    if (mRigidBody != nullptr) {
        if (mRigidBody->isAddedToWorld())
            mRigidBody->removeFromWorldImmediately();
        delete mRigidBody;
        mRigidBody = nullptr;
    }
}

}  // namespace ksys::world
