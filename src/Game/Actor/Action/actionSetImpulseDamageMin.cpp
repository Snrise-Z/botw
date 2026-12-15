#include "Game/Actor/Action/actionSetImpulseDamageMin.h"

#include <math/seadMathCalcCommon.h>
#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectAttack.h"

namespace uking::action {

SetImpulseDamageMin::SetImpulseDamageMin(const InitArg& arg) : ksys::act::ai::Action(arg) {}

SetImpulseDamageMin::~SetImpulseDamageMin() = default;

bool SetImpulseDamageMin::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

f32 SetImpulseDamageMin::getImpulseDamage() {
    return static_cast<f32>(
        getActor()->getParam()->getRes().mGParamList->getAttack()->mPower.ref());
}

// NON_MATCHING: the damage argument is allocated to the argument register directly instead of a
// temporary, and the reaction-level selection uses a comparison against zero instead of testing the
// sign bit; register allocation and instruction selection only.
void SetImpulseDamageMin::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* actor = getActor();
    const s32 damage = static_cast<s32>(getImpulseDamage());

    const s32 clamped_reaction_level = sead::Mathi::clamp((damage - 1) / 4, 0, 2);
    const s32 reaction_level = *mReactionLevel_s < 0 ? clamped_reaction_level : *mReactionLevel_s;

    ai::startThrownPhysics(actor, damage, reaction_level, *mIsGuardable_s, *mIsGuarantee_s, false,
                           false);
    mFlags.set(Flag::Changeable);
}

void SetImpulseDamageMin::leave_() {
    ai::stopThrownPhysics(getActor());
}

void SetImpulseDamageMin::loadParams_() {
    getStaticParam(&mReactionLevel_s, "ReactionLevel");
    getStaticParam(&mIsGuardable_s, "IsGuardable");
    getStaticParam(&mIsGuarantee_s, "IsGuarantee");
}

void SetImpulseDamageMin::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
