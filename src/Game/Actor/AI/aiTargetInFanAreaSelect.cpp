#include "Game/Actor/AI/aiTargetInFanAreaSelect.h"

#include <math/seadMathCalcCommon.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

TargetInFanAreaSelect::TargetInFanAreaSelect(const InitArg& arg) : TargetInAreaSelect(arg) {}

TargetInFanAreaSelect::~TargetInFanAreaSelect() = default;

bool TargetInFanAreaSelect::isFailed() const {
    if (mFlags.isOn(Flag::Failed))
        return true;
    return getCurrentChild()->isFailed();
}

bool TargetInFanAreaSelect::isFinished() const {
    if (mFlags.isOn(Flag::Finished))
        return true;
    return getCurrentChild()->isFinished();
}

bool TargetInFanAreaSelect::isChangeable() const {
    if (ksys::act::ai::Ai::isChangeable())
        return true;
    return getCurrentChild()->isChangeable();
}

bool TargetInFanAreaSelect::init_(sead::Heap* heap) {
    return TargetInAreaSelect::init_(heap);
}

void TargetInFanAreaSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    TargetInAreaSelect::enter_(params);
}

void TargetInFanAreaSelect::calc_() {
    TargetInAreaSelect::calc_();
}

void TargetInFanAreaSelect::leave_() {
    TargetInAreaSelect::leave_();
}

void TargetInFanAreaSelect::loadParams_() {
    TargetInAreaSelect::loadParams_();
    getStaticParam(&mNearYMax_s, "NearYMax");
    getStaticParam(&mNearYMin_s, "NearYMin");
    getStaticParam(&mFarYMax_s, "FarYMax");
    getStaticParam(&mFarYMin_s, "FarYMin");
    getStaticParam(&mXZRange_s, "XZRange");
    getStaticParam(&mAngle_s, "Angle");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

// NON_MATCHING: codegen only. The compiler materialises the result of the final Y range check with
// a conditional set instead of branching to the true/false return blocks like the original. The
// comparisons, the values and the result are identical.
bool TargetInFanAreaSelect::isTargetInArea() const {
    sead::Vector3f origin;
    getAreaOrigin(&origin);

    const sead::Vector3f pos = *mTargetPos_d;
    sead::Vector3f delta = pos - origin;
    delta.y = 0.0f;
    const f32 dy = pos.y - origin.y;

    sead::Vector3f dir;
    getAreaDir(&dir);

    const f32 dist = delta.normalize();
    if (delta.dot(dir) >= sead::Mathf::cos(*mAngle_s)) {
        if (dist > *mXZRange_s)
            return false;

        const f32 ratio = dist / *mXZRange_s;
        if (dy < sead::lerp(*mNearYMin_s, *mFarYMin_s, ratio))
            return false;
        if (sead::lerp(*mNearYMax_s, *mFarYMax_s, ratio) < dy)
            return false;
        return true;
    }
    return false;
}

void TargetInFanAreaSelect::addChildParams(ksys::act::ai::InlineParamPack* params) {
    params->addVec3(*mTargetPos_d, "TargetPos", -1);
}

void TargetInFanAreaSelect::addTargetPosToChildParams(ksys::act::ai::InlineParamPack* params) {
    params->addVec3(*mTargetPos_d, "TargetPos", -1);
}

void TargetInFanAreaSelect::getAreaOrigin(sead::Vector3f* out) const {
    mActor->getMtx().getTranslation(*out);
}

void TargetInFanAreaSelect::getAreaDir(sead::Vector3f* out) const {
    mActor->getMtx().getBase(*out, 2);
}

}  // namespace uking::ai
