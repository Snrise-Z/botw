#include "Game/Actor/Action/actionWillBallAttack.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectAttack.h"

namespace uking::action {

WillBallAttack::WillBallAttack(const InitArg& arg) : WillBallBase(arg) {}

WillBallAttack::~WillBallAttack() = default;

bool WillBallAttack::init_(sead::Heap* heap) {
    return WillBallBase::init_(heap);
}

// NON_MATCHING: the compiler keeps the calculated reaction level in its own register and copies
// the damage value straight into the call's first argument register, whereas the original selects
// the damage value as well; every value and branch is identical.
void WillBallAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    WillBallBase::enter_(params);

    const auto* attack = mActor->getParam()->getRes().mGParamList->getAttack();
    const s32 damage = static_cast<s32>(static_cast<f32>(attack->mPower.ref()));

    s32 reaction_level = (damage - 1) / 4;
    reaction_level = sead::Mathi::min(reaction_level, 2);
    if (damage < -2)
        reaction_level = 0;
    if (*mReactionLevel_s >= 0)
        reaction_level = *mReactionLevel_s;

    ai::startThrownPhysics(mActor, damage, reaction_level, *mIsAbleGuard_s, false, true, false);
}

void WillBallAttack::leave_() {
    WillBallBase::leave_();
    ai::stopThrownPhysics(getActor());
}

void WillBallAttack::loadParams_() {
    WillBallBase::loadParams_();
    getStaticParam(&mReactionLevel_s, "ReactionLevel");
    getStaticParam(&mIsAbleGuard_s, "IsAbleGuard");
}

void WillBallAttack::calc_() {
    WillBallBase::calc_();
}

}  // namespace uking::action
