#include "Game/Actor/actLynelBodyControlUnit.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/System/VFR.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::act {

void LynelBodyControlUnit::unbindBoneHandles(ksys::act::Actor* actor) {
    if (!actor || mFlags.isOffBit(0))
        return;

    actor->unbindBoneHandle(&mStandBone);
    mFlags.resetBit(0);
    if (mSpineBone.isBound()) {
        mFlags.resetBit(1);
        actor->unbindBoneHandle(&mSpineBone);
    }
}

// NON_MATCHING: the clamped angle stays in a register instead of being stored back to the
// local variable, and the compiler schedules the matrix column loads earlier in both projections.
void LynelBodyControlUnit::updateBodyRotation(ksys::act::Actor* actor) {
    if (mFlags.isOffBit(0))
        return;

    f32 weight = mStandBone.getRotationWeight();
    if (weight != mTargetStandWeight) {
        ksys::VFR::lerp(&weight, mTargetStandWeight, mBoneStandAddRatio, 1.0f, 0.01f);
        mStandBone.setRotationWeight(weight);
    }

    const auto& up = sead::Vector3f::ey;
    const f32 pi = sead::Mathf::pi();
    const auto toLocal = [actor](const sead::Vector3f& rotation) {
        const auto& mtx = actor->getMtx();
        return sead::Vector3f{rotation.dot(mtx.getBase(0)), rotation.dot(mtx.getBase(1)),
                              rotation.dot(mtx.getBase(2))};
    };

    sead::Vector3f local_rotation;
    if (mFlags.isOnBit(1)) {
        sead::Vector3f target;
        actor->getMtx().getBase(target, 1);
        target.normalize();
        chaseVecFrameRateAdjusted(&mUp, target, 0.1f, pi, pi * 0.01f);

        sead::Vector3f axis;
        f32 angle;
        ksys::util::calcRotationAxisAndAngle(&axis, &angle, mUp, up, up);
        angle = angle > mCorrectAngleMax ? mCorrectAngleMax : angle;
        local_rotation = toLocal(axis * angle);
    } else if (mUp != up) {
        // Keep correcting the spine until the body is upright again.
        chaseVecFrameRateAdjusted(&mUp, up, 0.1f, pi, pi * 0.01f);

        sead::Vector3f axis;
        f32 angle;
        ksys::util::calcRotationAxisAndAngle(&axis, &angle, mUp, up, up);
        local_rotation = toLocal(axis * angle);
    } else {
        if (mSpineBone.isBound())
            actor->unbindBoneHandle(&mSpineBone);
        return;
    }

    mSpineBone.getMtx().makeRT(local_rotation, sead::Vector3f::zero);
}

}  // namespace uking::act
