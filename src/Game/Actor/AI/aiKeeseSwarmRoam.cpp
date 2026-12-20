#include "Game/Actor/AI/aiKeeseSwarmRoam.h"

#include <math/seadMathCalcCommon.h>

namespace uking::ai {

namespace {
constexpr s32 cTableEntryNum = 10;

/// @returns @a index wrapped around so that it is in [0, cTableEntryNum).
s32 wrapIndex(s32 index) {
    index %= cTableEntryNum;
    if (index < 0)
        index = sead::Mathi::clampMin(index + cTableEntryNum, 0);
    return index;
}
}  // namespace

KeeseSwarmRoam::KeeseSwarmRoam(const InitArg& arg) : CircleMove(arg) {}

KeeseSwarmRoam::~KeeseSwarmRoam() = default;

bool KeeseSwarmRoam::init_(sead::Heap* heap) {
    if (!CircleMove::init_(heap))
        return false;

    mHeightOffsetTable.fill(0.0f);
    return true;
}

void KeeseSwarmRoam::enter_(ksys::act::ai::InlineParamPack* params) {
    CircleMove::enter_(params);
}

void KeeseSwarmRoam::leave_() {
    CircleMove::leave_();
}

void KeeseSwarmRoam::loadParams_() {
    CircleMove::loadParams_();
    getDynamicParam(&mCentralPos_d, "CentralPos");
}

void KeeseSwarmRoam::getCenterPos(sead::Vector3f* pos) {
    if (!pos)
        return;

    pos->set(*mCentralPos_d);
}

// NON_MATCHING: pure codegen difference. The original saves the angle before it saves the position
// pointer; our build saves the two in the opposite order. The calls and the computation are
// identical.
void KeeseSwarmRoam::calcCirclePos(f32 angle, f32 radius, sead::Vector3f* pos) {
    CircleMove::calcCirclePos(angle, radius, pos);

    if (pos)
        pos->y += interpolateTableByAngle(angle);
}

void KeeseSwarmRoam::calc_() {
    if (isCurrentChild("移動") && getCurrentChild()->isFailed()) {
        updateTableByAngle(mAngle);
        mDirectionSign = -mDirectionSign;
        CircleMove::moveToNextCirclePos(true);
    } else {
        CircleMove::calc_();
    }
}

// NON_MATCHING: pure codegen difference. The instruction scheduler interleaves the fractional
// weight computation and the clamping branch with the table index modulo operations in a different
// order; the instruction mix and the results are identical.
f32 KeeseSwarmRoam::interpolateTableByAngle(f32 angle) const {
    const f32 full_turn = 2.0f * sead::Mathf::pi();
    const f32 inv_full_turn = 1.0f / full_turn;

    // Normalise the angle into [0, 2π).
    angle -= static_cast<f32>(sead::Mathf::floor(angle * inv_full_turn)) * full_turn;

    // The table has one entry every tenth of a full turn.
    const f32 index_f = angle >= full_turn ? 0.0f : angle * cTableEntryNum * inv_full_turn;

    const s32 index0 = sead::Mathf::floor(index_f);
    const s32 index1 = sead::Mathf::ceil(index_f);
    const f32 weight = sead::Mathf::clamp(1.0f - (index_f - static_cast<f32>(index0)), 0.0f, 1.0f);

    const s32 i0 = wrapIndex(index0);
    const s32 i1 = wrapIndex(index1);
    if (i0 == i1)
        return mHeightOffsetTable[i0];

    return weight * mHeightOffsetTable[i0] + (1.0f - weight) * mHeightOffsetTable[i1];
}

}  // namespace uking::ai
