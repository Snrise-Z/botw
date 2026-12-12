#include "Game/Actor/AI/aiSeqTimeredTwoAction.h"
#include <math/seadMathCalcCommon.h>

namespace uking::ai {

SeqTimeredTwoAction::SeqTimeredTwoAction(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

SeqTimeredTwoAction::~SeqTimeredTwoAction() = default;

s32 SeqTimeredTwoAction::getFirstActionTime() const {
    return *mFirstActionTime_s;
}

s32 SeqTimeredTwoAction::getSecondActionTime() const {
    return *mSecondActionTime_s;
}

s32 SeqTimeredTwoAction::getAllActionTime() const {
    return *mAllActionTime_s;
}

bool SeqTimeredTwoAction::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

// NON_MATCHING: pure codegen difference. The inlined timer reset stores both floats of the first
// timer before both floats of the second one; the original interleaves them the other way around.
void SeqTimeredTwoAction::enter_(ksys::act::ai::InlineParamPack* params) {
    mHasFirstAction = getFirstActionTime() > 0;
    mFirstTimer.reset(static_cast<f32>(getFirstActionTime()));
    mSecondTimer.reset(static_cast<f32>(getSecondActionTime()));
    changeChild("先行動", params);
}

void SeqTimeredTwoAction::leave_() {
    ksys::act::ai::Ai::leave_();
}

void SeqTimeredTwoAction::loadParams_() {
    getStaticParam(&mFirstActionTime_s, "FirstActionTime");
    getStaticParam(&mSecondActionTime_s, "SecondActionTime");
    getStaticParam(&mAllActionTime_s, "AllActionTime");
}

// NON_MATCHING: pure codegen difference. The first timer's expiry check is encoded with a
// different floating-point condition code (semantically equal except for NaN).
void SeqTimeredTwoAction::calc_() {
    mFirstTimer.update();
    mSecondTimer.update();

    auto* child = getCurrentChild();
    if (!child->isFinished() && !child->isFailed()) {
        if (!child->isChangeable())
            return;
        if (getSecondActionTime() >= 1 && mSecondTimer.value <= sead::Mathf::epsilon()) {
            setFinished();
            return;
        }
        if (!mHasFirstAction)
            return;
        if (mFirstTimer.value > sead::Mathf::epsilon())
            return;
    }

    if (isCurrentChild("先行動")) {
        mHasFirstAction = getAllActionTime() > 0;
        const f32 time = static_cast<f32>(getAllActionTime());
        mFirstTimer.value = time;
        mFirstTimer.previous_value = time;
        changeChild("後行動");
    } else {
        setFinished();
    }
}

}  // namespace uking::ai
