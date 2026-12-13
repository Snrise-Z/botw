#include "KingSystem/World/worldUpdraftCylinder.h"

#include "KingSystem/Physics/RigidBody/physRigidBodyCylinder.h"

namespace ksys::world {

UpdraftCylinder::UpdraftCylinder() {}

UpdraftCylinder::~UpdraftCylinder() {
    if (mRigidBody != nullptr) {
        if (mRigidBody->isAddedToWorld())
            mRigidBody->removeFromWorldImmediately();
        delete mRigidBody;
        mRigidBody = nullptr;
    }
}

}  // namespace ksys::world
