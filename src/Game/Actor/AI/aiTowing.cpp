#include "Game/Actor/AI/aiTowing.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::ai {

// NON_MATCHING: clang merges the zero-initialisation of the towing members into a single memset;
// the values stored are identical.
Towing::Towing(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

Towing::~Towing() = default;

bool Towing::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void Towing::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void Towing::leave_() {
    if (auto* cc = mActor->getCharacterController()) {
        cc->setAngularVelocity(sead::Vector3f::zero);
        cc->setSpeed(0.0f);
        cc->setMotionType(ksys::act::MotionType::InAir);
        cc->setGravityFactor(1.0f);
    }
}

void Towing::loadParams_() {
    getStaticParam(&mKeepMaxTime_s, "KeepMaxTime");
    getStaticParam(&mStopTowingDef_s, "StopTowingDef");
    getStaticParam(&mMaxSpeed_s, "MaxSpeed");
    getStaticParam(&mInitSpeed_s, "InitSpeed");
    getStaticParam(&mAddSpeed_s, "AddSpeed");
    getStaticParam(&mStandardSpeed_s, "StandardSpeed");
    getStaticParam(&mBrakeDecSpeed_s, "BrakeDecSpeed");
    getStaticParam(&mAttFrontRate_s, "AttFrontRate");
    getStaticParam(&mSandCheckLength_s, "SandCheckLength");
    getStaticParam(&mSandCheckAngle_s, "SandCheckAngle");
}

void Towing::updateDashState() {
    switch (mDashState) {
    case 1:
        if (mSpeed >= *mMaxSpeed_s) {
            mDashState = 2;
            mKeepTimer.reset(*mKeepMaxTime_s);
        }
        break;
    case 2:
        mKeepTimer.update();
        if (mKeepTimer.value <= sead::Mathf::epsilon())
            mDashState = 3;
        break;
    case 3:
        if (mSpeed <= *mStandardSpeed_s)
            mDashState = 0;
        break;
    }
}

// NON_MATCHING: clang folds the OR of the on-ground flag in the low-speed path away, dropping two
// instructions; the value returned is identical.
bool Towing::canDash() const {
    bool off_ground;
    if (auto* controller = mActor->getCharacterController())
        off_ground = controller->getState() != 0;
    else
        off_ground = true;

    if (mSpeed < *mStandardSpeed_s) {
        if (off_ground)
            return false;
        return mDashState == 3;
    }

    if (off_ground || mDashState == 0)
        return !off_ground;
    return mDashState == 3;
}

bool Towing::hasDashTimerEnded() const {
    return mDashTimer.hasEnded(26.0f);
}

}  // namespace uking::ai
