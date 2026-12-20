#include "Game/Actor/AI/aiGroundAngleSelect.h"

#include <math/seadMathCalcCommon.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::ai {

// The two children the AI switches between: one for ground steeper than the configured slope
// angle, and one for flatter ground.
constexpr const char* cSlopeChild = "斜面";
constexpr const char* cFlatChild = "平地";

GroundAngleSelect::GroundAngleSelect(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

GroundAngleSelect::~GroundAngleSelect() = default;

bool GroundAngleSelect::isFailed() const {
    if (ksys::act::ai::Ai::isFailed())
        return true;
    return getCurrentChild()->isFailed();
}

bool GroundAngleSelect::isFinished() const {
    if (ksys::act::ai::Ai::isFinished())
        return true;
    return getCurrentChild()->isFinished();
}

bool GroundAngleSelect::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

bool GroundAngleSelect::isSlope() const {
    const f32 min_cos = sead::Mathf::cos(*mSlopeAngle_s);

    bool is_slope = false;
    if (auto* controller = getActor()->getCharacterController()) {
        sead::Vector3f normal;
        if (controller->getGroundNormalMaybe(&normal) && normal.y < min_cos)
            is_slope = true;
    }

    // The y component of the actor's local y axis: how much the actor's own transform is tilted
    // away from the vertical.
    if (!is_slope && *mIsCheckActorMtx_s && getActor()->getMtx().m[1][1] < min_cos)
        is_slope = true;

    return is_slope;
}

// NON_MATCHING: the original places the block that selects the "斜面" child after the one that
// selects the "平地" child, while the compiler lays them out the other way around here; the
// instructions themselves (and their order within each block) are the same.
void GroundAngleSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    if (isSlope())
        changeChild(cSlopeChild, params);
    else
        changeChild(cFlatChild, params);
}

// NON_MATCHING: same as enter_, the "斜面" child block is laid out before the "平地" child block
// instead of after it; all instructions are identical.
void GroundAngleSelect::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed() || !child->isChangeable())
        return;
    if (!*mIsCheckEveryFrame_s)
        return;

    if (isSlope()) {
        if (!isCurrentChild(cSlopeChild))
            changeChild(cSlopeChild, nullptr);
    } else {
        if (!isCurrentChild(cFlatChild))
            changeChild(cFlatChild, nullptr);
    }
}

void GroundAngleSelect::leave_() {
    ksys::act::ai::Ai::leave_();
}

void GroundAngleSelect::loadParams_() {
    getStaticParam(&mSlopeAngle_s, "SlopeAngle");
    getStaticParam(&mIsCheckEveryFrame_s, "IsCheckEveryFrame");
    getStaticParam(&mIsCheckActorMtx_s, "IsCheckActorMtx");
}

}  // namespace uking::ai
