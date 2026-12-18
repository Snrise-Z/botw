#include "Game/Actor/AI/aiLynelThreeBreathAttack.h"

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

LynelThreeBreathAttack::LynelThreeBreathAttack(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

LynelThreeBreathAttack::~LynelThreeBreathAttack() = default;

bool LynelThreeBreathAttack::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void LynelThreeBreathAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*mTargetPos_d, "TargetPos", -1);
    changeChild("先行動", &pack);
}

void LynelThreeBreathAttack::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        const f32 dist = getDistanceToTargetPos();

        if (*mNearRange_s >= dist) {
            setFinished();
            return;
        }

        if (*mFarRange_s > 0.0f && *mFarRange_s <= dist) {
            setFailed();
            return;
        }

        if (isEnemyTargetPlayer(mActor) && isTargetTakingLargeDamage()) {
            setFinished();
            return;
        }

        if (isCurrentChild("先行動")) {
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(*mTargetPos_d, "TargetPos", -1);
            changeChild("中行動", &pack);
            return;
        }

        if (isCurrentChild("中行動")) {
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(*mTargetPos_d, "TargetPos", -1);
            changeChild("後行動", &pack);
            return;
        }

        if (child->isFailed())
            setFailed();
        else
            setFinished();
        return;
    }

    child->isChangeable();
    getCurrentChild()->setDynamicParam(*mTargetPos_d, "TargetPos");
}

bool LynelThreeBreathAttack::isFinished() const {
    if (mFlags.isOn(Flag::Finished))
        return true;

    auto* child = getCurrentChild();
    if (!child->isFinished() && !child->isFailed())
        return false;

    const f32 dist = getDistanceToTargetPos();
    if (*mNearRange_s >= dist)
        return true;

    if (isEnemyTargetPlayer(mActor))
        return isTargetTakingLargeDamage();

    return false;
}

bool LynelThreeBreathAttack::isFailed() const {
    if (mFlags.isOn(Flag::Failed))
        return true;

    auto* child = getCurrentChild();
    if (!child->isFinished() && !child->isFailed())
        return false;

    const f32 dist = getDistanceToTargetPos();
    return *mFarRange_s > 0.0f && *mFarRange_s <= dist;
}

void LynelThreeBreathAttack::leave_() {
    ksys::act::ai::Ai::leave_();
}

void LynelThreeBreathAttack::loadParams_() {
    getStaticParam(&mNearRange_s, "NearRange");
    getStaticParam(&mFarRange_s, "FarRange");
    getStaticParam(&mIsCheckXZ_s, "IsCheckXZ");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai
