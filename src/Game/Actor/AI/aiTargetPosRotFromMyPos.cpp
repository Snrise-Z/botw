#include "Game/Actor/AI/aiTargetPosRotFromMyPos.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>
#include <random/seadGlobalRandom.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

TargetPosRotFromMyPos::TargetPosRotFromMyPos(const InitArg& arg) : TargetActorPos(arg) {}

TargetPosRotFromMyPos::~TargetPosRotFromMyPos() = default;

bool TargetPosRotFromMyPos::init_(sead::Heap* heap) {
    return TargetActorPos::init_(heap);
}

void TargetPosRotFromMyPos::enter_(ksys::act::ai::InlineParamPack* params) {
    sead::Vector3f angle;
    if (*mIsRandSign_s) {
        const f32 sign = static_cast<s32>(sead::GlobalRandom::instance()->getU32() & 2) - 1;
        angle = *mAngle_s * sign;
    } else {
        angle = *mAngle_s;
    }
    mAngle = angle;

    TargetActorPos::enter_(params);
}

void TargetPosRotFromMyPos::calc_() {
    TargetActorPos::calc_();
}

void TargetPosRotFromMyPos::leave_() {
    TargetActorPos::leave_();
}

// NON_MATCHING: register allocation and stack frame layout differ; the same parameters are read.
void TargetPosRotFromMyPos::loadParams_() {
    TargetActorPos::loadParams_();
    getStaticParam(&mIsRandSign_s, "IsRandSign");
    getStaticParam(&mAngle_s, "Angle");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mMinDist_s, "MinDist");
}

// NON_MATCHING: register allocation, instruction scheduling and stack frame layout differ; the same
// distance clamping and rotation are computed.
void TargetPosRotFromMyPos::getTargetPos(sead::Vector3f* pos) const {
    sead::Vector3f offset = *mTargetPos_d;
    sead::Vector3f base = getActor()->getMtx().getTranslation();
    offset -= base;

    const f32 min_dist = *mMinDist_s;
    const f32 dist = sead::Mathf::sqrt(offset.x * offset.x + offset.z * offset.z);
    if (dist < min_dist) {
        const sead::Vector3f horizontal(offset.x, 0.0f, offset.z);
        const f32 len = horizontal.length();
        if (len > 0.0f) {
            const f32 scale = min_dist / len;
            offset.x *= scale;
            offset.z *= scale;
        }
    }

    sead::Matrix34f mtx;
    mtx.makeR(mAngle);
    sead::Vector3f rotated;
    rotated.setRotated(mtx, offset);
    *pos = rotated + base;
}

}  // namespace uking::ai
