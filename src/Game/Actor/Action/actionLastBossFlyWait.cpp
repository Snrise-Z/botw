#include "Game/Actor/Action/actionLastBossFlyWait.h"

#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/System/VFR.h"

namespace uking::action {

LastBossFlyWait::LastBossFlyWait(const InitArg& arg) : ksys::act::ai::Action(arg) {}

LastBossFlyWait::~LastBossFlyWait() = default;

bool LastBossFlyWait::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void LastBossFlyWait::enter_(ksys::act::ai::InlineParamPack* params) {
    // Re-arm both timers unless the end time was explicitly kept (mIsResetEndTime_d) or already
    // set (a positive mEndTimer.value).
    if (*mIsResetEndTime_d || mEndTimer.value <= 0.0f) {
        mTimer.reset(*mTime_s);

        const f32 end_time =
            *mEndTimeRandRange_s * sead::GlobalRandom::instance()->getF32() + *mEndTime_s;
        mEndTimer.reset(end_time);
    }

    mBaseHeight = mActor->getMtx().getTranslation().y + *mBaseYOffset_s;
    mAmplitudePhase = 0.5f;
    mDamageCount = 0;

    playAS(mWaitAS_s.cstr(), true, 0, 0, -1.0f);

    if (*mEndTime_s <= 0.0f)
        setFinished();
}

void LastBossFlyWait::leave_() {
    auto* cc = mActor->getCharacterController();
    if (!cc)
        return;

    cc->setVelocity(sead::Vector3f::zero);
    cc->setAngularVelocity(sead::Vector3f::zero);
}

void LastBossFlyWait::loadParams_() {
    getStaticParam(&mDamageCounter_s, "DamageCounter");
    getStaticParam(&mAmplitude_s, "Amplitude");
    getStaticParam(&mTime_s, "Time");
    getStaticParam(&mMoveRate_s, "MoveRate");
    getStaticParam(&mEndTime_s, "EndTime");
    getStaticParam(&mEndTimeRandRange_s, "EndTimeRandRange");
    getStaticParam(&mBaseYOffset_s, "BaseYOffset");
    getStaticParam(&mIsChemicalOff_s, "IsChemicalOff");
    getStaticParam(&mWaitAS_s, "WaitAS");
    getDynamicParam(&mIsResetEndTime_d, "IsResetEndTime");
}

void LastBossFlyWait::calc_() {
    mTimer.update();
    if (mTimer.value <= sead::Mathf::epsilon()) {
        mTimer.reset(*mTime_s);
        mAmplitudePhase = -mAmplitudePhase;
    }

    if (auto* cc = mActor->getCharacterController()) {
        sead::Matrix34f mtx;
        calcFlyWaitMtx(&mtx);
        cc->setMtxForMove(mtx);
    }

    if (*mIsChemicalOff_s) {
        // The event name filter is left empty so that any matching AS trigger event counts.
        sead::SafeString event_name;
        if (uking::ai::checkASTriggerEvent(mActor, 0x3b, &event_name, 0, 0))
            onASTriggerEvent();
    }

    if (auto* damage_mgr = uking::act::getDamageMgrDerived(mActor)) {
        if (static_cast<s32>(damage_mgr->getDamage()) >= 1) {
            const s32 count = mDamageCount;
            ++mDamageCount;
            if (*mDamageCounter_s >= 1 && *mDamageCounter_s <= count)
                setFinished();
        }
    }

    if (*mEndTime_s >= 0.0f) {
        mEndTimer.update();
        if (mEndTimer.value <= sead::Mathf::epsilon())
            setFinished();
    }
}

// NON_MATCHING: pure codegen. The original keeps the copied transform's rows and the tx/ty/tz
// values in different registers and stack slots across the calls, and folds the final NaN guard
// into branchless selects instead of a compare-and-branch chain. Every call, condition and
// arithmetic operation is identical, and the code size is within 10% of the original.
void LastBossFlyWait::calcFlyWaitMtx(sead::Matrix34f* out) {
    sead::Matrix34f mtx = mActor->getMtx();
    const f32 tx = mtx.m[0][3];
    const f32 ty = mtx.m[1][3];
    const f32 tz = mtx.m[2][3];

    // Slowly approach the hover height while letting the amplitude swing the target up and down.
    const f32 target_y = mBaseHeight + *mAmplitude_s * mAmplitudePhase;
    f32 x = tx;
    f32 z = tz;
    f32 y = ty + *mMoveRate_s * (target_y - ty);

    // Keep drifting with the velocity the actor already had, scaled by the frame rate.
    if (auto* cc = mActor->getCharacterController()) {
        sead::Vector3f velocity;
        cc->getLinearVelocity(&velocity);
        if (!sead::Mathf::isNan(velocity.x) && !sead::Mathf::isNan(velocity.y) &&
            !sead::Mathf::isNan(velocity.z) && (velocity.x != 0.0f || velocity.z != 0.0f)) {
            velocity *= 1.0f / 30.0f;
            velocity.y = 0.0f;

            const f32 scale = static_cast<f32>(ksys::VFR::instance()->getFrameRate()) *
                              ksys::VFR::instance()->getRawDeltaTime();
            x = tx + scale * velocity.x * 0.98f;
            y += scale * velocity.y * 0.98f;
            z = tz + scale * velocity.z * 0.98f;
        }
    }

    // Fall back to the actor's own translation if any component turned out to be NaN.
    if (sead::Mathf::isNan(x) || sead::Mathf::isNan(y) || sead::Mathf::isNan(z)) {
        x = tx;
        y = ty;
        z = tz;
    }

    mtx.m[0][3] = x;
    mtx.m[1][3] = y;
    mtx.m[2][3] = z;
    *out = mtx;
}

f32* LastBossFlyWait::getBaseHeightPtr() {
    return &mBaseHeight;
}

bool LastBossFlyWait::isChangeable() const {
    return true;
}

}  // namespace uking::action
