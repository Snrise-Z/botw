#include "KingSystem/World/worldBurnDecorationGrasses.h"

#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace ksys::world {

BurnDecorationGrasses::BurnDecorationGrasses() = default;

BurnDecorationGrasses::~BurnDecorationGrasses() {
    if (mRigidBody) {
        if (mRigidBody->isAddedToWorld())
            mRigidBody->removeFromWorldImmediately();
        delete mRigidBody;
        mRigidBody = nullptr;
    }
}

}  // namespace ksys::world
