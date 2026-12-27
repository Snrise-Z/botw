#include "Game/Actor/Horse/actHorseJumpChecker.h"

#include "KingSystem/Physics/RigidBody/physRigidBodyCapsule.h"
#include "KingSystem/Physics/System/physQueryContactPointInfo.h"

namespace uking::act {

HorseJumpChecker::HorseJumpChecker() = default;

HorseJumpChecker::~HorseJumpChecker() {
    delete mCapsule;
    delete mNarrowCapsule;
    if (mContactPointInfo)
        ksys::phys::QueryContactPointInfo::free(mContactPointInfo);
}

}  // namespace uking::act
