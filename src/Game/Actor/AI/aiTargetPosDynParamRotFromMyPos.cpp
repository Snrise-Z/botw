#include "Game/Actor/AI/aiTargetPosDynParamRotFromMyPos.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

TargetPosDynParamRotFromMyPos::TargetPosDynParamRotFromMyPos(const InitArg& arg)
    : TargetActorPos(arg) {}

TargetPosDynParamRotFromMyPos::~TargetPosDynParamRotFromMyPos() = default;

bool TargetPosDynParamRotFromMyPos::init_(sead::Heap* heap) {
    return TargetActorPos::init_(heap);
}

void TargetPosDynParamRotFromMyPos::enter_(ksys::act::ai::InlineParamPack* params) {
    TargetActorPos::enter_(params);
}

void TargetPosDynParamRotFromMyPos::calc_() {
    TargetActorPos::calc_();
}

void TargetPosDynParamRotFromMyPos::leave_() {
    TargetActorPos::leave_();
}

void TargetPosDynParamRotFromMyPos::loadParams_() {
    TargetActorPos::loadParams_();
    getStaticParam(&mMinDist_s, "MinDist");
    getDynamicParam(&mAngle_d, "Angle");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void TargetPosDynParamRotFromMyPos::getBasePos(sead::Vector3f* pos) const {
    getActor()->getMtx().getTranslation(*pos);
}

// NON_MATCHING: register allocation and stack frame layout differ; the same distance clamping and
// rotation are computed.
void TargetPosDynParamRotFromMyPos::getTargetPos(sead::Vector3f* pos) const {
    sead::Vector3f offset = *mTargetPos_d;
    sead::Vector3f base;
    getBasePos(&base);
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
    mtx.makeR(*mAngle_d);
    sead::Vector3f rotated;
    rotated.setRotated(mtx, offset);
    *pos = rotated + base;
}

}  // namespace uking::ai
