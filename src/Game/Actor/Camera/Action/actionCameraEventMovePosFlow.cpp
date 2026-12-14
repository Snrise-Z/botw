#include "Game/Actor/Camera/Action/actionCameraEventMovePosFlow.h"

#include <math/seadMathCalcCommon.h>
#include <prim/seadSafeString.h>

namespace uking::action {

CameraEventMovePosFlow::CameraEventMovePosFlow(const InitArg& arg) : CameraEventMovePosBase(arg) {}

f32 CameraEventMovePosFlow::getPatternFovy(const Pattern& pattern) const {
    return sead::Mathf::deg2rad(*pattern.mFovy_s);
}

bool CameraEventMovePosFlow::isAccept1FrameDelay() const {
    return *mAccept1FrameDelay_d;
}

// NON_MATCHING: instruction scheduling / stack frame only. The original keeps the address of
// every pattern-based parameter live across the whole string building block and spills several
// of them, while this build recomputes each address right before its call site.
void CameraEventMovePosFlow::loadEventParamsImpl_() {
    CameraEventMovePosBase::loadEventParamsImpl_();

    // The base class stores the append-mode parameters and the pattern values as const pointers
    // because the plain action loads them as static parameters; this action loads them as dynamic
    // parameters, so the const has to be dropped for the writers.
    getStaticParam(&mBaseMode_s, "BaseMode");
    getDynamicParam_2(const_cast<s32**>(&mTargetActor1_s), "TargetActor1");
    getDynamicParam_2(const_cast<s32**>(&mTargetActor2_s), "TargetActor2");
    getDynamicParam_2(const_cast<s32**>(&mAtAppendMode_s), "AtAppendMode");
    getDynamicParam_2(const_cast<s32**>(&mPosAppendMode_s), "PosAppendMode");
    getDynamicParam_2(const_cast<s32**>(&mFovyAppendMode_s), "FovyAppendMode");
    getDynamicParam_2(const_cast<s32**>(&mMotionMode_s), "MotionMode");
    getDynamicParam_2(&mCount_d, "Count");
    getDynamicParam_2(&mCushion_d, "Cushion");
    getDynamicParam_2(&mStartCalcOnly_d, "StartCalcOnly");
    getDynamicParam_2(&mCollisionInterpolateSkip_d, "CollisionInterpolateSkip");
    getDynamicParam_2(&mAccept1FrameDelay_d, "Accept1FrameDelay");
    getDynamicParam(&mActorName1_s, "ActorName1");
    getDynamicParam(&mActorName2_s, "ActorName2");
    getDynamicParam(&mUniqueName1_s, "UniqueName1");
    getDynamicParam(&mUniqueName2_s, "UniqueName2");
    getDynamicParam(&mGameDataVec3fCameraPos_s, "GameDataVec3fCameraPos");
    getDynamicParam(&mGameDataVec3fCameraAt_s, "GameDataVec3fCameraAt");

    sead::FixedSafeString<16> pattern{"Pattern"};
    pattern.appendWithFormat("%d", 1);

    sead::FixedSafeString<32> name;
    name = pattern;
    name.append("AtX");
    getDynamicParam_2(const_cast<f32**>(&mPattern.mAtX_s), name);
    name = pattern;
    name.append("AtY");
    getDynamicParam_2(const_cast<f32**>(&mPattern.mAtY_s), name);
    name = pattern;
    name.append("AtZ");
    getDynamicParam_2(const_cast<f32**>(&mPattern.mAtZ_s), name);
    name = pattern;
    name.append("PosX");
    getDynamicParam_2(const_cast<f32**>(&mPattern.mPosX_s), name);
    name = pattern;
    name.append("PosY");
    getDynamicParam_2(const_cast<f32**>(&mPattern.mPosY_s), name);
    name = pattern;
    name.append("PosZ");
    getDynamicParam_2(const_cast<f32**>(&mPattern.mPosZ_s), name);
    name = pattern;
    name.append("Fovy");
    getDynamicParam_2(const_cast<f32**>(&mPattern.mFovy_s), name);
    name = pattern;
    name.append("Use");
    getStaticParam(&mPattern.mUse_s, name);
}

}  // namespace uking::action
