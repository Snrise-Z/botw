#include "Game/Actor/AI/aiInsectRoam.h"

#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

InsectRoam::InsectRoam(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

InsectRoam::~InsectRoam() = default;

bool InsectRoam::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void InsectRoam::enter_(ksys::act::ai::InlineParamPack* params) {
    mTerritoryRadius =
        *mTerritoryRadius_s + *mTerritoryRadiusRnd_s * sead::GlobalRandom::instance()->getF32();
    mIsFailed = false;

    mDirection.x = getActor()->getMtx().m[0][2];
    mDirection.y = getActor()->getMtx().m[1][2];
    mDirection.z = getActor()->getMtx().m[2][2];
    mDirection.normalize();
    mTargetPos.x = getActor()->getMtx().m[0][3];
    mTargetPos.y = getActor()->getMtx().m[1][3];
    mTargetPos.z = getActor()->getMtx().m[2][3];
    mHomeDirection.set(getActor()->getMtx().m[0][2], getActor()->getMtx().m[1][2],
                       getActor()->getMtx().m[2][2]);
    mHomePos = mTargetPos;
    mForwardDirection.set(0.0f, 0.0f, 1.0f);
    mTimer.reset(0.0f, -1.0f);

    changeChild("徘徊待機");
}

void InsectRoam::leave_() {
    ksys::act::ai::Ai::leave_();
}

void InsectRoam::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("徘徊歩行")) {
            mIsFailed = child->isFailed();
            changeChild("徘徊待機");
        } else {
            // The result is unused, but the original code calls this regardless.
            isCurrentChild("徘徊待機");
            changeToWanderWalkChild();
        }
    }

    if (isCurrentChild("徘徊歩行") && *mMoveSpeed_s > 0.0f) {
        mTimer.update();
        if (mTimer.value <= sead::Mathf::epsilon() && child->isChangeable()) {
            mForwardDirection.set(0.0f, 0.0f, -1.0f);
            mIsFailed = true;
            changeChild("徘徊待機");
        }
    }
}

void InsectRoam::changeToWanderWalkChild() {
    calcRandomWanderDest(this, &mTargetPos, &mDirection);

    if (*mMoveSpeed_s > 0.0f)
        mTimer.reset(*mMoveDist_s / *mMoveSpeed_s + 30.0f, -1.0f);

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(mTargetPos, "TargetPos", -1);
    changeChild("徘徊歩行", &pack);
}

void InsectRoam::loadParams_() {
    getStaticParam(&mTerritoryRadius_s, "TerritoryRadius");
    getStaticParam(&mTerritoryRadiusRnd_s, "TerritoryRadiusRnd");
    getStaticParam(&mMoveDist_s, "MoveDist");
    getStaticParam(&mMoveSpeed_s, "MoveSpeed");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai
