#include "Game/Actor/actGuardianAimBeamState.h"

#include <math/seadMatrix.h>
#include <random/seadGlobalRandom.h>
#include <xlink2/xlink2Event.h>
#include <xlink2/xlink2EventELink.h>
#include <xlink2/xlink2Util.h>

#include <gsys/gsysModel.h>
#include <gsys/gsysModelUnit.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Effect/eftXLinkEffect.h"
#include "KingSystem/Sound/sndSound.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/System/VFR.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::act {

namespace {

xlink2::EventELink::DelayEmitParam* getDelayEmitParam(xlink2::Event* event) {
    return reinterpret_cast<xlink2::EventELink::DelayEmitParam*>(reinterpret_cast<u8*>(event) +
                                                                 sizeof(xlink2::Event));
}

/// Points an emitted ELink event at `pos` and gives it a uniform scale of `scale`.
void setEffectParams(xlink2::HandleELink& handle, const sead::Vector3f& pos, f32 scale) {
    auto* event = handle.getEvent();
    if (event == nullptr || event->getCreateId() != u32(handle.getCreateId()))
        return;

    auto* param = getDelayEmitParam(event);
    param->position = pos;
    param->scale.set(scale, scale, scale);
    param->flag1.setBit(2);
}

/// Orients an emitted ELink event using `mtx` and gives it a uniform scale of 1.
void setEffectMtx(xlink2::HandleELink& handle, const sead::Matrix34f& mtx) {
    auto* event = handle.getEvent();
    if (event == nullptr || event->getCreateId() != u32(handle.getCreateId()))
        return;

    auto* param = getDelayEmitParam(event);
    param->matrix34f = mtx;
    param->scale.set(1.0f, 1.0f, 1.0f);
    param->flag1.setBit(3);
}

/// Fades out an ELink event held by `handle`, logging the asset key name.
void fadeELink(xlink2::HandleELink& handle, s32 fade) {
    auto* event = handle.getEvent();
    if (event == nullptr || event->getCreateId() != u32(handle.getCreateId()))
        return;

    auto* user = event->getUserInstance();
    user->checkAndErrorCallInCalc(
        "HandleELink::fade(%s)", xlink2::solveOffset<char>(event->getAssetCallTable()->keyNamePos));
    user->printLogFadeOrKill(
        handle.getEvent(), "HandleELink::fade(%s)",
        xlink2::solveOffset<char>(handle.getEvent()->getAssetCallTable()->keyNamePos));
    handle.getEvent()->fade(fade);
}

/// Fades out an SLink event held by `handle`, logging the asset key name.
void fadeSLink(xlink2::HandleSLink& handle, s32 fade) {
    auto* event = handle.getEvent();
    if (event == nullptr || event->getCreateId() != u32(handle.getCreateId()))
        return;

    auto* user = event->getUserInstance();
    user->checkAndErrorCallInCalc(
        "HandleSLink::fade(%s)", xlink2::solveOffset<char>(event->getAssetCallTable()->keyNamePos));
    user->printLogFadeOrKill(
        handle.getEvent(), "HandleSLink::fade(%s)",
        xlink2::solveOffset<char>(handle.getEvent()->getAssetCallTable()->keyNamePos));
    handle.getEvent()->fade(fade);
}

/// Writes the two components of the laser emitter's emission scale that DelayEmitParam flag bit 10
/// applies (the third component is left as-is).
void setEmissionScale(xlink2::EventELink::DelayEmitParam* param, f32 x, f32 y) {
    // xlink2 still groups the emission-scale vector into an unnamed byte block (at offset 0x74 of
    // the delay-emit parameter, right after emissionIntervalScale), so derive it from that field.
    auto& emissionScale = *reinterpret_cast<sead::Vector3f*>(&param->emissionIntervalScale + 4);
    emissionScale.x = x;
    emissionScale.y = y;
    param->flag1.setBit(10);
}

}  // namespace

GuardianAimBeamState::GuardianAimBeamState() {}

GuardianAimBeamState::~GuardianAimBeamState() = default;

// NON_MATCHING: clang materialises the uniform effect scale as a single 64-bit constant instead
// of an `orr`ed register pair and schedules the target position/scale stores differently; the
// values written and the control flow are identical.
bool GuardianAimBeamState::init(ksys::act::Actor* actor, const sead::SafeString& targetEffectName,
                                const sead::SafeString& laserEffectName,
                                const sead::SafeString& beamEffectName,
                                const sead::SafeString& searchSoundName,
                                const sead::SafeString& lockingSoundName,
                                const sead::SafeString& lockedSoundName, f32 fluctuationRange,
                                f32 fluctuationSpan, f32 fluctuationTime, f32 targetOffsetY,
                                const sead::Vector3f& pos, const sead::SafeString& nodeName,
                                const sead::Vector3f& nodeOffset) {
    mActor = actor;
    mFluctuationRange = fluctuationRange;
    mFluctuationSpan = fluctuationSpan;
    mFluctuationTime = fluctuationTime;

    mTargetEffect = ksys::eft::searchAndEmitELink(mActor, targetEffectName.cstr());
    mLaserEffect = ksys::eft::searchAndEmitELink(mActor, laserEffectName.cstr());
    if (!beamEffectName.isEmpty())
        mBeamEffect = ksys::eft::searchAndEmitELink(mActor, beamEffectName.cstr());

    setEffectParams(mTargetEffect, pos, 1.0f);

    mTargetOffsetY = targetOffsetY;

    mFluctuationTargetPos = sead::Vector3f(
        sead::GlobalRandom::instance()->getF32Range(-mFluctuationRange, mFluctuationRange),
        sead::GlobalRandom::instance()->getF32Range(-mFluctuationRange, mFluctuationRange),
        sead::GlobalRandom::instance()->getF32Range(-mFluctuationRange, mFluctuationRange));

    mFluctuationOffset = sead::Vector3f::zero;

    mSearchSound = ksys::snd::searchAndEmitSLink(mActor, searchSoundName.cstr(), false);

    mLockedSoundName = lockedSoundName;
    mLockingSoundName = lockingSoundName;

    if (nodeName.isEmpty() || actor->getModel() == nullptr)
        mBoneKey.getKey().reset();
    else
        mBoneKey.search(actor->getModel(), nodeName);

    mNodeOffset = nodeOffset;
    mTimer = 0.0f;
    return true;
}

// NON_MATCHING: clang uses a different register allocation and instruction schedule for the
// fluctuation clamp/movement and the bone transform, emits equivalent comparison conditions, and
// materialises the uniform effect scale as a single 64-bit constant instead of an `orr`ed register
// pair; the computation and control flow are identical.
void GuardianAimBeamState::update(const sead::Vector3f& pos) {
    if (mFluctuationRange > 0.0f) {
        f32 rate = 1.0f;
        if (mFluctuationTime > 1.0f)
            rate = 1.0f / mFluctuationTime;
        const f32 step = rate * ksys::VFR::instance()->getDeltaFrame();

        f32 next;
        bool reset;
        if (mFluctuationRange >= 0.0f) {
            next = mFluctuationRange - step;
            reset = next <= 0.0f || next > mFluctuationRange;
        } else {
            next = step + mFluctuationRange;
            reset = next >= 0.0f || next < mFluctuationRange;
        }
        mFluctuationRange = reset ? 0.0f : next;

        if (reset) {
            fadeSLink(mSearchSound, 0);
            mLockingSound = ksys::snd::searchAndEmitSLink(mActor, mLockingSoundName.cstr(), false);
        }

        rate = 1.0f;
        if (mFluctuationSpan > 1.0f)
            rate = 1.0f / mFluctuationSpan;
        const f32 speed = rate * ksys::VFR::instance()->getDeltaFrame();

        const sead::Vector3f diff = mFluctuationTargetPos - mFluctuationOffset;
        const f32 dist = diff.length();
        if (dist <= speed) {
            mFluctuationOffset = mFluctuationTargetPos;
            mFluctuationTargetPos.x =
                sead::GlobalRandom::instance()->getF32Range(-mFluctuationRange, mFluctuationRange);
            mFluctuationTargetPos.y =
                sead::GlobalRandom::instance()->getF32Range(-mFluctuationRange, mFluctuationRange);
            mFluctuationTargetPos.z =
                sead::GlobalRandom::instance()->getF32Range(-mFluctuationRange, mFluctuationRange);
        } else {
            const f32 factor = speed / dist;
            mFluctuationOffset.x += diff.x * factor;
            mFluctuationOffset.y += diff.y * factor;
            mFluctuationOffset.z += diff.z * factor;
        }
    }

    const sead::Vector3f targetPos = pos + sead::Vector3f::ey * mTargetOffsetY + mFluctuationOffset;

    sead::Vector3f beamPos;
    if (mBoneKey.isValid() && mActor->getModel() != nullptr) {
        sead::Matrix34f mtx;
        mActor->getModel()
            ->getUnits()[mBoneKey.getKey().model_unit_index]
            ->mModelUnit->safeGetBoneWorldMatrix(&mtx, mBoneKey.getKey().bone_index);
        mtx.getTranslation(beamPos);
        if (mNodeOffset.x != 0.0f || mNodeOffset.y != 0.0f || mNodeOffset.z != 0.0f)
            beamPos.setMul(mtx, mNodeOffset);
    } else {
        beamPos = mActor->getMtx().getTranslation();
    }

    const sead::Vector3f diff = targetPos - beamPos;
    const f32 dist = diff.length();
    if (dist <= 0.0f) {
        ksys::Timer::update(&mTimer, 1.0f);
        return;
    }

    const sead::Vector3f dir = diff * (1.0f / dist);

    sead::Matrix34f mtx;
    ksys::util::makeDirMtx(mtx, dir, sead::Vector3f::ey, beamPos, false);

    setEffectMtx(mLaserEffect, mtx);
    if (auto* event = mLaserEffect.getEvent()) {
        if (event->getCreateId() == u32(mLaserEffect.getCreateId()))
            setEmissionScale(getDelayEmitParam(event), 1.0f, dist);
    }

    sead::Vector3f effectPos = sead::Vector3f::ez;
    effectPos.multScalar(dist);
    effectPos.mul(mtx);
    setEffectParams(mTargetEffect, effectPos, 1.0f);
    mBeamPos = effectPos;

    ksys::Timer::update(&mTimer, 1.0f);
}

// NON_MATCHING: clang stores the temporary emit handles at different stack slots and materialises
// the uniform effect scale as a single 64-bit constant instead of an `orr`ed register pair; the
// effects and control flow are identical.
void GuardianAimBeamState::end(const sead::SafeString& effectName) {
    fadeELink(mLaserEffect, -1);
    fadeELink(mTargetEffect, -1);
    fadeELink(mBeamEffect, -1);

    ksys::snd::searchAndEmitSLink(mActor, mLockedSoundName.cstr(), false);

    fadeSLink(mSearchSound, 0);
    fadeSLink(mLockingSound, 0);

    mTimer = 0.0f;

    auto effect = ksys::eft::searchAndEmitELink(mActor, effectName.cstr());
    setEffectParams(effect, mBeamPos, 1.0f);
}

}  // namespace uking::act
