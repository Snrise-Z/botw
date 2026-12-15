#include "Game/Actor/Action/actionSiteBossBowMoveForArrowRain.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/System/Timer.h"

namespace uking::action {

SiteBossBowMoveForArrowRain::SiteBossBowMoveForArrowRain(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

SiteBossBowMoveForArrowRain::~SiteBossBowMoveForArrowRain() = default;

bool SiteBossBowMoveForArrowRain::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

// NON_MATCHING: only instruction scheduling and register allocation differ (the MoveTarget
// transform uses the same loads, multiplies, adds and stores).
void SiteBossBowMoveForArrowRain::enter_(ksys::act::ai::InlineParamPack* params) {
    playAS(mASName_s.cstr(), false, 0, 0, -1.0f);

    mSpeed = 0.0f;
    mTargetPos = mActor->getMtx() * *mMoveTarget_s;
    mMoveTime = 0.0f;
    mTimeLimit = 120.0f;

    if (auto* cc = mActor->getCharacterController())
        cc->setAngularVelocity(sead::Vector3f::zero);
}

void SiteBossBowMoveForArrowRain::leave_() {
    if (auto* cc = mActor->getCharacterController()) {
        cc->setVelocity(sead::Vector3f::zero);
        cc->setAngularVelocity(sead::Vector3f::zero);
    }
}

void SiteBossBowMoveForArrowRain::loadParams_() {
    getStaticParam(&mFirstMoveSpeed_s, "FirstMoveSpeed");
    getStaticParam(&mFirstAccelFrame_s, "FirstAccelFrame");
    getStaticParam(&mSecondMoveSpeed_s, "SecondMoveSpeed");
    getStaticParam(&mSecondAccelFrame_s, "SecondAccelFrame");
    getStaticParam(&mASName_s, "ASName");
    getStaticParam(&mMoveTarget_s, "MoveTarget");
}

// NON_MATCHING: only instruction scheduling and register allocation differ; every value, call,
// branch and store matches the original.
void SiteBossBowMoveForArrowRain::calc_() {
    ksys::Timer::update(&mMoveTime, 1.0f);
    ksys::Timer::update(&mTimeLimit, -1.0f);

    if (mTimeLimit < 0.0f) {
        setFailed();
        return;
    }

    auto* cc = mActor->getCharacterController();
    if (!cc) {
        setFailed();
        return;
    }

    sead::Vector3f pos;
    mActor->getMtx().getTranslation(pos);
    sead::Vector3f dir = mTargetPos - pos;
    const f32 dist = dir.normalize();

    if (dist < mSpeed) {
        cc->setPosition(mTargetPos);
        setFinished();
        return;
    }

    if (mMoveTime < *mFirstAccelFrame_s) {
        if (*mFirstAccelFrame_s > 0.0f)
            sead::Mathf::chase(&mSpeed, *mFirstMoveSpeed_s,
                               *mFirstMoveSpeed_s / *mFirstAccelFrame_s);
    } else if (mMoveTime < *mFirstAccelFrame_s + *mSecondAccelFrame_s) {
        if (*mSecondAccelFrame_s > 0.0f)
            sead::Mathf::chase(&mSpeed, *mSecondMoveSpeed_s,
                               *mSecondMoveSpeed_s / *mSecondAccelFrame_s);
    } else if (dist >= mSpeed * 8.0f) {
        mSpeed = *mSecondMoveSpeed_s;
    } else {
        // Close to the target: decelerate towards FirstMoveSpeed.
        const f32 diff = *mFirstMoveSpeed_s - mSpeed;
        if (sead::Mathf::abs(diff) <= 0.01f) {
            mSpeed = *mFirstMoveSpeed_s;
        } else {
            f32 step = sead::Mathf::abs(diff) * 0.33f;
            if (step > mSpeed * 0.5f)
                step = diff < 0.0f ? -(mSpeed * 0.5f) : mSpeed * 0.5f;
            else if (step < 0.01f)
                step = sead::Mathf::sign(diff) * 0.01f;
            else
                step = diff * 0.33f;
            mSpeed += step;
        }
    }

    cc->setPosition(pos + dir * mSpeed);
}

}  // namespace uking::action
