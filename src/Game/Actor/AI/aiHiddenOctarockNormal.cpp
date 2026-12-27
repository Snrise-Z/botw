#include "Game/Actor/AI/aiHiddenOctarockNormal.h"

#include <random/seadGlobalRandom.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

static constexpr s32 cNoticeTypes[] = {0, 2};

s32 HiddenOctarockNormal::getNoticeType(s32 index) {
    return cNoticeTypes[index];
}

s32 HiddenOctarockNormal::getNumNoticeTypes() {
    return std::size(cNoticeTypes);
}

HiddenOctarockNormal::HiddenOctarockNormal(const InitArg& arg) : EnemyNormal(arg) {}

HiddenOctarockNormal::~HiddenOctarockNormal() = default;

bool HiddenOctarockNormal::init_(sead::Heap* heap) {
    return EnemyNormal::init_(heap);
}

void HiddenOctarockNormal::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemyNormal::enter_(params);
}

// NON_MATCHING: the compiler materializes the child name after resetting the target rather than
// preparing its address alongside the TargetPos key. The calls are in the same order.
void HiddenOctarockNormal::changeToWigReactionChild() {
    mWigReactionPending = false;
    s32 delay = mWigReactionDelayMin;
    if (mWigReactionDelayMax != mWigReactionDelayMin)
        delay =
            sead::GlobalRandom::instance()->getS32Range(mWigReactionDelayMin, mWigReactionDelayMax);
    mWigReactionTimer = static_cast<f32>(delay);

    ksys::act::ai::InlineParamPack pack;
    const auto& target =
        hasEnemyTarget(mActor) ? *getEnemyTargetPos(mActor) : act::getPlayerPosition();
    pack.addVec3(target, "TargetPos", -1);
    resetEnemyTarget(mActor);
    changeChild("カツラ反応", &pack);
    if (*mIsIvalidateSight_s) {
        if (auto* awareness = mActor->getAwareness())
            awareness->enableSensor(0);
    }
}

void HiddenOctarockNormal::changeToWait() {
    EnemyNormal::changeToWait();
    if (*mIsIvalidateSight_s) {
        if (auto* awareness = mActor->getAwareness())
            awareness->disableSensor(0);
    }
}

void HiddenOctarockNormal::getNoticeResponse(NextState& out, s32 notice_type) {
    if (isCurrentChild("カツラ反応") || isCurrentChild("攻撃反応") ||
        (getNoticeType(notice_type) == 2 && *mIsSealHearing_s)) {
        out.state = -1;
        return;
    }
    EnemyNormal::getNoticeResponse(out, notice_type);
}

void HiddenOctarockNormal::getNextStateOnChildEnd(NextState& out) {
    if (!isCurrentChild("攻撃反応") || !getEnemyTargetLink(mActor))
        out.state = -1;
}

bool HiddenOctarockNormal::isChangeable() const {
    return ksys::act::ai::Ai::isChangeable() && !isCurrentChild("攻撃反応");
}

void HiddenOctarockNormal::leave_() {
    EnemyNormal::leave_();
}

void HiddenOctarockNormal::loadParams_() {
    EnemyNormal::loadParams_();
    getStaticParam(&mOptionHitReactionDelay_s, "OptionHitReactionDelay");
    getStaticParam(&mIsSitDown_s, "IsSitDown");
    getStaticParam(&mIsHitGround_s, "IsHitGround");
    getStaticParam(&mIsReactionByWigHit_s, "IsReactionByWigHit");
    getStaticParam(&mIsHide_s, "IsHide");
    getStaticParam(&mIsIvalidateSight_s, "IsIvalidateSight");
    getStaticParam(&mIsSealHearing_s, "IsSealHearing");
    getMapUnitParam(&mIsNearCreate_m, "IsNearCreate");
}

}  // namespace uking::ai
