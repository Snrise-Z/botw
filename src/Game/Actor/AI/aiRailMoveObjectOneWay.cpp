#include "Game/Actor/AI/aiRailMoveObjectOneWay.h"

#include <math/seadMathCalcCommon.h>

#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Map/mapRail.h"

namespace uking::ai {

RailMoveObjectOneWay::RailMoveObjectOneWay(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

RailMoveObjectOneWay::~RailMoveObjectOneWay() {
    // The empty statement keeps the out-of-line destructor from being folded into a thunk that
    // skips the vtable update.
    ;
}

bool RailMoveObjectOneWay::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

// NON_MATCHING: pure codegen difference. The compiler merges the two adjacent byte stores that
// set mDir and mBasicSig to 1 into a single halfword store; the state machine and all calls are
// identical.
void RailMoveObjectOneWay::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* actor = mActor;
    mRail = actor->getRail(0);

    if (mRail) {
        mNumPoints = mRail->getNumPoints();
        mCurPos = 0.0f;
        mBasicSig = false;
        mReachedEnd = false;
    }

    if (!mRail) {
        mCurPos = 0.0f;
        mBasicSig = false;
        mReachedEnd = false;
        changeToStop();
        return;
    }

    if (actor->checkBasicSig()) {
        if (auto* as_list = actor->getASList(); as_list && as_list->hasAS(mASKeyName_On_s))
            changeAS(mASKeyName_On_s.cstr(), true, 0, 0);

        mDir = 1;
        mBasicSig = true;
        mTargetPos = mCurPos + 1.0f;
        changeToMove();
        return;
    }

    if (auto* as_list = actor->getASList(); as_list && as_list->hasAS(mASKeyName_Off_s))
        changeAS(mASKeyName_Off_s.cstr(), false, 0, 0);

    mDir = 0;
    changeToStop();
}

void RailMoveObjectOneWay::changeToMove() {
    ksys::act::ai::InlineParamPack pack;

    sead::Vector3f start = sead::Vector3f::zero;
    sead::Vector3f target = sead::Vector3f::zero;
    if (mRail) {
        start = mRail->calcTranslate(mCurPos);
        target = mRail->calcTranslate(mTargetPos);
    }

    pack.addVec3(start, "DynStartPos", -1);
    pack.addVec3(target, "DynTargetPos", -1);
    changeChild("移動", &pack);
}

void RailMoveObjectOneWay::changeToStop() {
    ksys::act::ai::InlineParamPack pack;

    sead::Vector3f pos;
    mActor->getMtx().getTranslation(pos);
    f32 wait_time = 0.0f;
    if (mRail) {
        mRail->calcTranslate(&pos, mCurPos);
        wait_time = mRail->getPointWaitFrame(static_cast<s32>(mCurPos));
    }

    pack.addFloat(wait_time, "DynStopTime", -1);
    pack.addVec3(pos, "DynStopPos", -1);
    changeChild("停止", &pack);
}

void RailMoveObjectOneWay::updateStopPosition() {
    const f32 max = static_cast<f32>(mNumPoints) - 1.0f;

    if (sead::Mathf::abs(mCurPos - static_cast<f32>(static_cast<s32>(mCurPos))) <= 0.0f) {
        const f32 target = mTargetPos;
        mCurPos = target;
        if (mDir == 2)
            mTargetPos = target - 1.0f;
        else if (mDir == 1)
            mTargetPos = target + 1.0f;
    }

    mCurPos = sead::Mathf::clamp(mCurPos, 0.0f, max);
    mTargetPos = sead::Mathf::clamp(mTargetPos, 0.0f, max);
}

// NON_MATCHING: pure codegen difference. The register allocation and instruction scheduling of
// the independent loads, stores and arithmetic differ (e.g. the clamp is emitted as a select
// instead of a branch and the rail point count is reloaded instead of being recomputed); the
// operations and calls are identical.
void RailMoveObjectOneWay::calc_() {
    auto* actor = mActor;
    auto* child = getCurrentChild();

    if (child->isFinished() || child->isFailed()) {
        mCurPos = mTargetPos;
        changeToStop();
        return;
    }

    if (!child->isChangeable())
        return;

    if (mBasicSig != actor->checkBasicSig()) {
        mBasicSig = actor->checkBasicSig();
        mReachedEnd = false;

        if (mDir == 0) {
            mDir = actor->checkBasicSig() ? 1 : 2;
            if (auto* as_list = actor->getASList(); as_list && as_list->hasAS(mASKeyName_On_s))
                changeAS(mASKeyName_On_s.cstr(), true, 0, 0);
        } else if (mDir == 2) {
            mDir = 1;
        } else if (mDir == 1) {
            mDir = 2;
        }

        if (isCurrentChild("移動"))
            moveAlongRail();
        else if (isCurrentChild("停止"))
            updateStopPosition();
        else
            return;

        changeToMove();
        return;
    }

    if (!isCurrentChild("停止"))
        return;
    if (mDir == 0 || mReachedEnd)
        return;

    updateStopPosition();
    updateOnReachRailEnd();
    if (!mReachedEnd)
        changeToMove();
}

// NON_MATCHING: pure codegen difference. The register allocation and instruction scheduling of
// the independent loads, stores and arithmetic differ (the rail point count and actor position
// loads are scheduled differently and the clamp is emitted as a select instead of a branch); the
// operations and calls are identical.
void RailMoveObjectOneWay::moveAlongRail() {
    if (!mRail)
        return;

    auto* actor = mActor;

    f32 base = 0.0f;
    f32 offset = 0.0f;
    switch (mDir) {
    case 1:
        base = static_cast<f32>(sead::Mathf::ceil(mCurPos));
        offset = -1.0f;
        break;
    case 2:
        base = static_cast<f32>(sead::Mathf::floor(mCurPos));
        offset = 1.0f;
        break;
    default:
        break;
    }

    const f32 next = sead::Mathf::clamp(base + offset, 0.0f, static_cast<f32>(mNumPoints) - 1.0f);

    const sead::Vector3f start = mRail->calcTranslate(base);
    const sead::Vector3f target_pos = mRail->calcTranslate(mTargetPos);

    const f32 segment_len = (target_pos - start).length();
    const f32 actor_len = (actor->getMtx().getTranslation() - start).length();
    f32 ratio = actor_len / segment_len;
    ratio = sead::Mathf::clamp(ratio, 0.0f, 1.0f);

    if (mDir == 1) {
        mCurPos = base - ratio;
        mTargetPos = next + 1.0f;
    } else if (mDir == 2) {
        mCurPos = base + ratio;
        mTargetPos = next - 1.0f;
    }

    mCurPos = sead::Mathf::clamp(mCurPos, 0.0f, static_cast<f32>(mNumPoints) - 1.0f);
    mTargetPos = sead::Mathf::clamp(mTargetPos, 0.0f, static_cast<f32>(mNumPoints) - 1.0f);
}

void RailMoveObjectOneWay::updateOnReachRailEnd() {
    auto* actor = mActor;
    const f32 cur = mCurPos;
    const s32 last = mNumPoints - 1;
    const s32 idx = static_cast<s32>(cur);

    bool reached = false;
    if (last == idx && sead::Mathf::abs(cur - static_cast<f32>(last)) <= 0.0f)
        reached = true;

    if (!reached) {
        if (idx != 0)
            return;
        if (!(sead::Mathf::abs(cur) <= 0.0f))
            return;
        if (mDir != 2)
            return;
    }

    if (auto* as_list = actor->getASList(); as_list && as_list->hasAS(mASKeyName_Off_s))
        changeAS(mASKeyName_Off_s.cstr(), false, 0, 0);

    mDir = 0;
    mReachedEnd = true;
}

void RailMoveObjectOneWay::applyParams() {
    mRail = mActor->getRail(0);
    if (mRail)
        mNumPoints = mRail->getNumPoints();
}

void RailMoveObjectOneWay::leave_() {
    ksys::act::ai::Ai::leave_();
}

void RailMoveObjectOneWay::loadParams_() {
    getStaticParam(&mASKeyName_On_s, "ASKeyName_On");
    getStaticParam(&mASKeyName_Off_s, "ASKeyName_Off");
}

}  // namespace uking::ai
