#include "Game/Actor/Action/actionWaterFloatFreeze.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/actCombatActor.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/AS/asSequence.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorBoneControl.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/XLink/xlinkActorEffects.h"

namespace uking::action {

WaterFloatFreeze::WaterFloatFreeze(const InitArg& arg) : WaterFloatImmobile(arg) {}

WaterFloatFreeze::~WaterFloatFreeze() = default;

void WaterFloatFreeze::enter_(ksys::act::ai::InlineParamPack* params) {
    WaterFloatImmobile::enter_(params);

    if (auto* as_list = mActor->getASList())
        as_list->invokeSequenceFunction(0, 0, &ksys::as::Sequence::setModelEffectAmount, 0.0f);

    if (auto* physics = mActor->getPhysics()) {
        physics->enableModelEffect();
        physics->setRagdollImpulsesDisabled(true);
    }

    if (auto* xlink = mActor->getXLink())
        xlink->mFlags |= u32(ksys::xlink::ActorEffects::Flag::Frozen);

    if (auto* bone_control = mActor->getActorBoneControl())
        bone_control->stop();
}

void WaterFloatFreeze::leave_() {
    WaterFloatImmobile::leave_();

    if (*mIsKeepFreeze_a) {
        *mIsKeepFreeze_a = false;
        return;
    }

    if (auto* combat_actor = sead::DynamicCast<uking::act::CombatActor>(mActor))
        combat_actor->clearElementState(3);

    if (auto* as_list = mActor->getASList())
        as_list->invokeSequenceFunction(0, 0, &ksys::as::Sequence::setModelEffectAmount, 1.0f);

    if (auto* physics = mActor->getPhysics()) {
        physics->disableModelEffect();
        physics->setRagdollImpulsesDisabled(false);
    }

    if (auto* cc = mActor->getCharacterController())
        cc->setMaxSlopeAngle45(false);

    if (auto* xlink = mActor->getXLink())
        xlink->mFlags &= ~u32(ksys::xlink::ActorEffects::Flag::Frozen);

    if (auto* bone_control = mActor->getActorBoneControl())
        bone_control->resume();
}

void WaterFloatFreeze::loadParams_() {
    WaterFloatImmobile::loadParams_();
    getAITreeVariable(&mIsKeepFreeze_a, "IsKeepFreeze");
}

void WaterFloatFreeze::calc_() {
    WaterFloatImmobile::calc_();

    if (auto* combat_actor = sead::DynamicCast<uking::act::CombatActor>(mActor)) {
        if (!combat_actor->hasElementState(3))
            setFinished();
    }
}

}  // namespace uking::action
