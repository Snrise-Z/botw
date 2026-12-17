#include "Game/Actor/Action/actionLynelSpinAttack.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>

#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actRideableBase.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/seadVectorUtil.h"

namespace uking::action {

LynelSpinAttack::LynelSpinAttack(const InitArg& arg) : ForkWeaponAttack(arg) {}

LynelSpinAttack::~LynelSpinAttack() {
    // Without an optimization barrier the compiler folds this destructor into the base
    // class's and drops the vtable pointer store; the original emits it.
    asm("");
}

bool LynelSpinAttack::init_(sead::Heap* heap) {
    return ForkWeaponAttack::init_(heap);
}

void LynelSpinAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    ForkWeaponAttack::enter_(params);

    mFlags.reset(Flag::Changeable);

    const sead::SafeString& as_name = mStartASName_s;
    if (auto* rideable = mActor->getRideableUnchecked())
        uking::act::playASByName(&rideable->mASController, as_name);

    playAS(as_name.cstr(), false, *mTargetBone_s, *mSeqBank_s, -1.0f);

    mState = State::Start;
    mSide = TargetSide::None;
}

void LynelSpinAttack::leave_() {
    ForkWeaponAttack::leave_();
}

void LynelSpinAttack::loadParams_() {
    ForkWeaponAttack::loadParams_();
    getStaticParam(&mMinLoopTime_s, "MinLoopTime");
    getStaticParam(&mLoopEndAngle_s, "LoopEndAngle");
    getStaticParam(&mStartASName_s, "StartASName");
    getStaticParam(&mLoopASName_s, "LoopASName");
    getStaticParam(&mEndASName_s, "EndASName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

// NON_MATCHING: the compiler folds the "target is on the other side" test into the branches that
// classify the target's side: the sign of the cross product is used directly by the test instead of
// the computed side value, and the "behind" case jumps straight to the final side store since it
// can never match. The side classification, the test and the side store are otherwise identical,
// but the different layout needs one more callee-saved register and a slightly larger stack frame.
void LynelSpinAttack::calc_() {
    auto* as_list = mActor->getASList();
    auto* cc = mActor->getCharacterController();
    auto* rideable = mActor->getRideableUnchecked();
    if (as_list && cc && rideable)
        updateAnimalMotionFromAS(rideable, as_list, cc);

    if (mState == State::Start) {
        // Wait for the start AS to play out, then start the endless spin.
        if (isFinishedAS(0, 0)) {
            mState = State::Loop;

            const sead::SafeString& as_name = mLoopASName_s;
            if (auto* rideable = mActor->getRideableUnchecked())
                uking::act::playASByName(&rideable->mASController, as_name);
            playAS(as_name.cstr(), false, *mTargetBone_s, *mSeqBank_s, -1.0f);
            mTimer.reset(static_cast<f32>(*mMinLoopTime_s));
        }
    } else if (mState == State::Loop) {
        if (mTimer.value <= sead::Mathf::epsilon()) {
            // The spin AS finished; check whether the spin has swept past the target.
            sead::Vector3f front_dir;
            uking::action::getActorFrontOnGravityPlane(&front_dir, mActor);
            sead::rotateY(&front_dir, -*mLoopEndAngle_s);

            sead::Vector3f dir = *mTargetPos_d - mActor->getMtx().getTranslation();
            dir.y = 0.0f;
            dir.normalize();

            TargetSide side;
            if (dir.dot(front_dir) <= 0.0f) {
                side = TargetSide::Behind;
            } else if (dir.x * front_dir.z - dir.z * front_dir.x < 0.0f) {
                side = TargetSide::Right;
            } else {
                side = TargetSide::Left;
            }

            // Only a target that moved to the other side ends the spin; a target that is behind the
            // actor or stayed on the same side keeps it going.
            if ((side == TargetSide::Right && mSide == TargetSide::Left) ||
                (side == TargetSide::Left && mSide == TargetSide::Right)) {
                mState = State::End;

                const sead::SafeString& as_name = mEndASName_s;
                if (auto* rideable = mActor->getRideableUnchecked())
                    uking::act::playASByName(&rideable->mASController, as_name);
                playAS(as_name.cstr(), false, *mTargetBone_s, *mSeqBank_s, -1.0f);
            }

            mSide = side;
        } else {
            mTimer.update();
        }
    } else if (mState == State::End) {
        // The end AS finished, so the spin attack is over.
        if (isFinishedAS(0, 0))
            setFinished();
    }

    ForkWeaponAttackBase::calc_();
}

}  // namespace uking::action
