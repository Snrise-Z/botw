#include "Game/Actor/actSandworm.h"

#include "Game/Actor/Damage/actClothReactionUnit.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::act {

void Sandworm::getBodyCenterPos(sead::Vector3f* out) {
    if (mBodyCenter && mBodyCenter->isAddedToWorld()) {
        mBodyCenter->getCenterOfMassInWorld(out);
        return;
    }
    Actor::getWorldPos(out);
}

void Sandworm::setGroundClothReactionActive(bool active) {
    if (!mClothReactionUnit)
        return;
    if (auto* ground = mClothReactionUnit->mBgGround) {
        if (active)
            ground->activate();
        else
            ground->deactivate();
    }
}

}  // namespace uking::act
