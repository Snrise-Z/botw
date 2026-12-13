#include "KingSystem/World/worldTornado.h"

#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "aal/Shape.h"

namespace ksys::world {

Tornado::Tornado() {}

Tornado::~Tornado() {
    if (mRigidBody != nullptr) {
        if (mRigidBody->isAddedToWorld())
            mRigidBody->removeFromWorldImmediately();
        delete mRigidBody;
        mRigidBody = nullptr;
    }

    if (mShape != nullptr) {
        mShape->destroy();
        mShape = nullptr;
    }
}

}  // namespace ksys::world
