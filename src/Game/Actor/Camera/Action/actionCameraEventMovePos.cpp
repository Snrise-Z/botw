#include "Game/Actor/Camera/Action/actionCameraEventMovePos.h"

#include <prim/seadSafeString.h>

namespace uking::action {

CameraEventMovePos::CameraEventMovePos(const InitArg& arg) : CameraEventMovePosBase(arg) {}

f32 CameraEventMovePos::getPatternFovy(const Pattern& pattern) const {
    return *pattern.mFovy_s;
}

bool CameraEventMovePos::isAccept1FrameDelay() const {
    return *mAccept1FrameDelay_s;
}

// NON_MATCHING: instruction scheduling / stack frame only. The original keeps the address of
// every pattern-based parameter live across the whole string building block and spills several
// of them, while this build recomputes each address right before its call site.
void CameraEventMovePos::loadEventParamsImpl_() {
    CameraEventMovePosBase::loadEventParamsImpl_();

    getStaticParam(&mTargetActor1_s, "TargetActor1");
    getStaticParam(&mTargetActor2_s, "TargetActor2");
    getStaticParam(&mAtAppendMode_s, "AtAppendMode");
    getStaticParam(&mPosAppendMode_s, "PosAppendMode");
    getStaticParam(&mFovyAppendMode_s, "FovyAppendMode");
    getStaticParam(&mBaseMode_s, "BaseMode");
    getStaticParam(&mMotionMode_s, "MotionMode");
    getDynamicParam_2(&mCount_d, "Count");
    getDynamicParam_2(&mCushion_d, "Cushion");
    getDynamicParam_2(&mStartCalcOnly_d, "StartCalcOnly");
    getDynamicParam_2(&mCollisionInterpolateSkip_d, "CollisionInterpolateSkip");
    getStaticParam(&mAccept1FrameDelay_s, "Accept1FrameDelay");
    getStaticParam(&mActorName1_s, "ActorName1");
    getStaticParam(&mActorName2_s, "ActorName2");
    getStaticParam(&mUniqueName1_s, "UniqueName1");
    getStaticParam(&mUniqueName2_s, "UniqueName2");

    sead::FixedSafeString<16> pattern{"Pattern"};
    pattern.appendWithFormat("%d", 1);

    sead::FixedSafeString<32> name;
    name = pattern;
    name.append("AtX");
    getStaticParam(&mPattern.mAtX_s, name);
    name = pattern;
    name.append("AtY");
    getStaticParam(&mPattern.mAtY_s, name);
    name = pattern;
    name.append("AtZ");
    getStaticParam(&mPattern.mAtZ_s, name);
    name = pattern;
    name.append("PosX");
    getStaticParam(&mPattern.mPosX_s, name);
    name = pattern;
    name.append("PosY");
    getStaticParam(&mPattern.mPosY_s, name);
    name = pattern;
    name.append("PosZ");
    getStaticParam(&mPattern.mPosZ_s, name);
    name = pattern;
    name.append("Fovy");
    getStaticParam(&mPattern.mFovy_s, name);
    name = pattern;
    name.append("Use");
    getStaticParam(&mPattern.mUse_s, name);
}

}  // namespace uking::action
