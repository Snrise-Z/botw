#include "Game/Actor/Action/actionLandRagdoll.h"

#include <prim/seadRuntimeTypeInfo.h>
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actDynamicActor.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

LandRagdoll::LandRagdoll(const InitArg& arg) : Ragdoll(arg) {}

LandRagdoll::~LandRagdoll() = default;

bool LandRagdoll::init_(sead::Heap* heap) {
    return Ragdoll::init_(heap);
}

void LandRagdoll::enter_(ksys::act::ai::InlineParamPack* params) {
    Ragdoll::enter_(params);
}

void LandRagdoll::leave_() {
    Ragdoll::leave_();

    if (auto* actor = sead::DynamicCast<ksys::act::Actor>(mActor))
        static_cast<uking::act::DynamicActor*>(actor)->setRagdollMode(true);

    uking::act::addTgtRigidBodiesToWorld(mActor);
}

void LandRagdoll::loadParams_() {
    Ragdoll::loadParams_();
}

void LandRagdoll::calc_() {
    Ragdoll::calc_();
}

}  // namespace uking::action
