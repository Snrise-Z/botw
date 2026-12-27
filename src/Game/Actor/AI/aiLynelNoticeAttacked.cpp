#include "Game/Actor/AI/aiLynelNoticeAttacked.h"

#include <math/seadMathCalcCommon.h>
#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

LynelNoticeAttacked::LynelNoticeAttacked(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

LynelNoticeAttacked::~LynelNoticeAttacked() = default;

bool LynelNoticeAttacked::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

inline bool LynelNoticeAttacked::shouldReturnHome() const {
    if (*mLynelNoticeAttackRepeatNum_a <= *mRepeatMax_s)
        return false;
    sead::Vector3f home;
    mActor->getHomePos(&home);
    const auto delta = home - mActor->getMtx().getTranslation();
    return delta.x * delta.x + delta.z * delta.z >=
           sead::Mathf::square(*mForceReturnDistFromHomePos_s);
}

void LynelNoticeAttacked::enter_(ksys::act::ai::InlineParamPack* params) {
    if (*mRepeatResetTime_s > 0)
        mRepeatResetTimer.reset(static_cast<f32>(*mRepeatResetTime_s));
    else
        mRepeatResetTimer.reset(1.0f, 0.0f);
    mActor->getMtx().getTranslation(mStartPos);

    ++*mLynelNoticeAttackRepeatNum_a;
    if (shouldReturnHome()) {
        *mLynelNoticeAttackRepeatNum_a = 0;
        sead::Vector3f home;
        mActor->getHomePos(&home);
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(home, "TargetPos", -1);
        changeChild("強制帰還", &pack);
        return;
    }

    const auto changeToNotFound = [this] {
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(*mTargetPos_d, "TargetPos", -1);
        changeChild("未発見", &pack);
    };
    auto* target = getEnemyTargetLinkOrEmpty(mActor);
    if (!target->hasProc()) {
        changeToNotFound();
        return;
    }
    auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
    if (enemy && enemy->mInterestTargetLink == *target)
        changeToFindChild();
    else
        changeToNotFound();
}

void LynelNoticeAttacked::changeToFindChild() {
    sead::Vector3f pos;
    if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor))
        enemy->mInterestTargetMtx.getTranslation(pos);
    else
        pos = uking::act::getPlayerPosition();

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(pos, "TargetPos", -1);
    changeChild("発見", &pack);
}

void LynelNoticeAttacked::calc_() {
    if (mRepeatResetTimer.value <= sead::Mathf::epsilon()) {
        *mLynelNoticeAttackRepeatNum_a = 0;
        mRepeatResetTimer.reset(1.0f, 0.0f);
    } else {
        mRepeatResetTimer.update();
    }

    if (*mLynelNoticeAttackRepeatNum_a > 0) {
        const auto delta = mActor->getMtx().getTranslation() - mStartPos;
        if (delta.x * delta.x + delta.z * delta.z > sead::Mathf::square(4.0f))
            *mLynelNoticeAttackRepeatNum_a = 0;
    }
}

void LynelNoticeAttacked::leave_() {
    ksys::act::ai::Ai::leave_();
}

void LynelNoticeAttacked::loadParams_() {
    getStaticParam(&mRepeatMax_s, "RepeatMax");
    getStaticParam(&mRepeatResetTime_s, "RepeatResetTime");
    getStaticParam(&mForceReturnDistFromHomePos_s, "ForceReturnDistFromHomePos");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getAITreeVariable(&mLynelNoticeAttackRepeatNum_a, "LynelNoticeAttackRepeatNum");
}

}  // namespace uking::ai
