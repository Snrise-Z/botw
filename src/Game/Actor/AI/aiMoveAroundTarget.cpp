#include "Game/Actor/AI/aiMoveAroundTarget.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>
#include <random/seadGlobalRandom.h>
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

MoveAroundTarget::MoveAroundTarget(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

MoveAroundTarget::~MoveAroundTarget() = default;

bool MoveAroundTarget::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

inline void MoveAroundTarget::resetTurnTime() {
    // The ordered endpoints can straddle the entire signed range.
    const u32 span = u32(mMaxTurnTime) - u32(mMinTurnTime);
    s32 time = mMinTurnTime;
    if (span != 0)
        time = s32(u32(time) + sead::GlobalRandom::instance()->getU32(span));
    mTurnTime = static_cast<f32>(time);
}

// NON_MATCHING: the compiler tests the unsigned span itself for zero rather than the flags
// from the subtraction. Equal endpoints still skip the random draw.
void MoveAroundTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    mKeepTargetTimer.reset(-1.0f);
    mRange.reset(*mStartRange_s, *mChangeRangeRate_s);
    const s32 base = *mTurnTimeBase_s;
    const s32 end = s32(u32(base) + u32(*mTurnTimeRand_s));
    mMinTurnTime = sead::Mathi::min(base, end);
    mMaxTurnTime = sead::Mathi::max(base, end);
    resetTurnTime();
    changeToCirclingMoveChild();
}

void MoveAroundTarget::changeToCirclingMoveChild() {
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(calcNextCirclingTargetPos(), "TargetPos", -1);
    changeChild("移動", &pack);
}

// NON_MATCHING: the compiler keeps more of the candidate coordinates in float registers
// and reverses the branch joining the last successful probe with the other cached result.
sead::Vector3f MoveAroundTarget::calcNextCirclingTargetPos() {
    ksys::Timer::update(&mTurnTime, -1.0f);
    auto* actor = mActor;
    const auto pos = actor->getMtx().getTranslation();
    const auto target = *mTargetPos_d;
    auto front = actor->getMtx().getBase(2);
    front.normalize();
    sead::Vector3f dir = target - pos;
    dir.y = 0.0f;
    dir.normalize();

    const f32 step = sead::Mathf::deg2rad(40.0f);
    const f32 angle = front.cross(dir).y >= 0.0f ? step : -step;
    sead::Matrix33f rotation;
    rotation.makeR({0.0f, angle, 0.0f});
    dir = -dir;
    dir.rotate(rotation);
    dir.normalize();

    const auto next = target + dir * mRange.value;
    sead::Vector3f hit;
    if (act::checkNavMeshLineOfSightFromActorToPosMaybe(-1.0f, -1.0f, actor, next, &hit, -1)) {
        if (mTurnTime <= 0.0f) {
            mCachedTargetPos = calcCirclingPos(angle, pos, target);
            mKeepTargetTimer.reset(20.0f);
            return mCachedTargetPos;
        }
        mKeepTargetTimer.reset(-1.0f);
        return next;
    }

    // Test one unit beyond each alternative but move only as far as the candidate itself.
    for (const f32 scale : {0.9f, 1.6f}) {
        const auto candidate = target + dir * mRange.value * scale;
        auto approach = candidate - pos;
        approach.normalize();
        if (act::checkNavMeshLineOfSightFromActorToPosMaybe(-1.0f, -1.0f, actor,
                                                            candidate + approach, &hit, -1)) {
            mCachedTargetPos = candidate;
            mKeepTargetTimer.reset(20.0f);
            return candidate;
        }
    }
    mCachedTargetPos = calcCirclingPos(angle, pos, target);
    mKeepTargetTimer.reset(5.0f);
    return mCachedTargetPos;
}

bool MoveAroundTarget::isChangeable() const {
    return mFlags.isOn(Flag::Changeable) && ksys::act::ai::Ai::isChangeable();
}

// NON_MATCHING: the span is tested for zero separately and the radius reload is delayed until
// after the rotated direction has passed the nonzero length check.
sead::Vector3f MoveAroundTarget::calcCirclingPos(f32 angle, const sead::Vector3f& pos,
                                                 const sead::Vector3f& target) {
    resetTurnTime();
    sead::Vector3f dir = pos - target;
    dir.y = 0.0f;
    const f32 distance = dir.normalize();
    if (distance > mRange.value * 1.1f) {
        sead::Matrix33f rotation;
        rotation.makeR({0.0f, -angle, 0.0f});
        dir.rotate(rotation);
        const f32 length = dir.length();
        if (length > 0.0f)
            dir *= mRange.value / length;
        return target + dir;
    }
    return pos + dir * 3.0f;
}

void MoveAroundTarget::leave_() {
    ksys::act::ai::Ai::leave_();
}

void MoveAroundTarget::loadParams_() {
    getStaticParam(&mTurnTimeBase_s, "TurnTimeBase");
    getStaticParam(&mTurnTimeRand_s, "TurnTimeRand");
    getStaticParam(&mStartRange_s, "StartRange");
    getStaticParam(&mEndRange_s, "EndRange");
    getStaticParam(&mChangeRangeRate_s, "ChangeRangeRate");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai
