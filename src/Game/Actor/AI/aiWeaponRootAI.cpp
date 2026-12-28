#include "Game/Actor/AI/aiWeaponRootAI.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySet.h"
#include "KingSystem/Physics/System/physInstanceSet.h"

namespace uking::ai {

WeaponRootAI::WeaponRootAI(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

WeaponRootAI::~WeaponRootAI() = default;

bool WeaponRootAI::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void WeaponRootAI::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void WeaponRootAI::leave_() {
    ksys::act::ai::Ai::leave_();
}

void WeaponRootAI::loadParams_() {
    getStaticParam(&mBlinkFrame_s, "BlinkFrame");
    getStaticParam(&mFallOutSpeed_s, "FallOutSpeed");
    getStaticParam(&mLandNoiseLevel_s, "LandNoiseLevel");
    getMapUnitParam(&mIsFixedPlace_m, "IsFixedPlace");
    getMapUnitParam(&mIsEmitLandNoise_m, "IsEmitLandNoise");
}

void WeaponRootAI::setBodyMotionType(ksys::phys::MotionType motion_type) {
    const sead::SafeString group_name = "Body";
    auto* physics = mActor->getPhysics();
    if (!physics)
        return;

    auto* group = physics->findBodyGroupByName(group_name);
    if (!group)
        return;

    if (auto* body = group->findBodyByHavokName("Body"))
        body->changeMotionType(motion_type);
}

}  // namespace uking::ai
