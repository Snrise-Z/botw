#include "Game/Actor/Action/actionWaterUpDownAnmDrivenMove.h"

#include <math/seadMathCalcCommon.h>
#include <prim/seadStringUtil.h>

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/System/physRayCastBodyQuery.h"
#include "KingSystem/System/VFR.h"

namespace uking::action {

namespace {

/// Scales @a base by the frame delta like VFR::multiply, but keeps the sign of a negative base
/// the same way the original frame-rate-dependent scaling does.
inline f32 frameRateScaledPow(f32 base) {
    if (base >= 0.0f)
        return sead::Mathf::pow(base, ksys::VFR::instance()->getDeltaFrame());

    return -sead::Mathf::pow(-base, ksys::VFR::instance()->getDeltaFrame());
}

}  // namespace

WaterUpDownAnmDrivenMove::WaterUpDownAnmDrivenMove(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

WaterUpDownAnmDrivenMove::~WaterUpDownAnmDrivenMove() = default;

bool WaterUpDownAnmDrivenMove::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void WaterUpDownAnmDrivenMove::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* cc = mCCAccessor.getCharacterController(mActor);
    mCCAccessor.changeMotionType(cc, ksys::act::MotionType::Hover);

    playAS(mASName_s.cstr(), false, 0, 0, -1.0f);

    mWaterExitReactionState.mProgress = -1.0f;
    mWaterExitReactionState.mThreshold = 0.5f;
    uking::act::initWaterExitReactionState(&mWaterExitReactionState, mActor);
}

void WaterUpDownAnmDrivenMove::leave_() {
    mCCAccessor.resetMotionType(mCCAccessor.getCharacterController(mActor));
}

void WaterUpDownAnmDrivenMove::loadParams_() {
    getStaticParam(&mInWaterDepth_s, "InWaterDepth");
    getStaticParam(&mTargetDepth_s, "TargetDepth");
    getStaticParam(&mPosReduceRatio_s, "PosReduceRatio");
    getStaticParam(&mRotReduceRatio_s, "RotReduceRatio");
    getStaticParam(&mASName_s, "ASName");
}

// NON_MATCHING: pure codegen; the animation event and the rate/velocity locals are assigned
// different local stack locations. Every value, call and branch is identical.
void WaterUpDownAnmDrivenMove::calc_() {
    auto* as_list = mActor->getASList();
    if (!as_list)
        return setFailed();
    auto* cc = mActor->getCharacterController();
    if (!cc)
        return setFailed();

    ksys::as::ASEvent event;
    if (as_list->invokeSequenceCallback(0x2f, &event, 0, 0, &ksys::as::getASEventForSecondSlot, 0,
                                        true)) {
        f32 rate = 1.0f;
        if (!sead::StringUtil::tryParseF32(&rate, event.mName) ||
            (rate <= sead::Mathf::epsilon() && rate >= -sead::Mathf::epsilon()))
            rate = 1.0f;

        f32 depth = mActor->getDepthInWater();
        if (depth > 0.0f)
            depth = mActor->getDepthInWater();
        else
            depth = getWaterSurfaceHeightBelow() - mActor->getMtx().getTranslation().y;

        mDepthRate =
            sead::Mathf::clampMin((depth - *mInWaterDepth_s - *mTargetDepth_s) / rate, 0.0f);
    }

    if (as_list->invokeSequenceCallback(0x2f, nullptr, 0, 0, &ksys::as::getASEventForFourthSlot, 0,
                                        true)) {
        sead::Vector3f velocity;
        cc->getLinearVelocity(&velocity);

        velocity.y = as_list->getAnimDrivenMoveVec().y * 30.0f * mDepthRate;
        velocity.x *= frameRateScaledPow(*mPosReduceRatio_s);
        velocity.z *= frameRateScaledPow(*mPosReduceRatio_s);

        cc->setVelocity(velocity);
    } else {
        uking::act::dampLinearVelocity(mActor, *mPosReduceRatio_s);
    }

    updateRotation(cc);

    if (isFinishedAS(0, 0))
        setFinished();

    uking::act::checkWaterExitReactionMaybe(&mWaterExitReactionState, mActor);
}

void WaterUpDownAnmDrivenMove::updateRotation(ksys::phys::CharacterController* cc) {
    uking::act::reduceAngularVelocityByRatio(mActor, *mRotReduceRatio_s);
}

f32 WaterUpDownAnmDrivenMove::getWaterSurfaceHeightBelow() {
    ksys::phys::RayCastBodyQuery raycast(nullptr, ksys::phys::GroundHit::HitAll);

    sead::Vector3f start;
    start.x = mActor->getMtx().getTranslation().x;
    start.y = mActor->getMtx().getTranslation().y;
    start.z = mActor->getMtx().getTranslation().z;
    sead::Vector3f end = start;
    end.y -= 10.0f;

    raycast.setStart(start);
    raycast.setEnd(end);
    raycast.enableLayer(ksys::phys::ContactLayer::EntityWater);

    if (raycast.worldRayCast(ksys::phys::ContactLayerType::Entity)) {
        sead::Vector3f hit;
        raycast.getHitPosition(&hit);
        return hit.y;
    }

    return end.y - 1.0f;
}

}  // namespace uking::action
