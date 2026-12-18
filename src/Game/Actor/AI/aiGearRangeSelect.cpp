#include "Game/Actor/AI/aiGearRangeSelect.h"

#include "Game/Actor/actRideable.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

GearRangeSelect::GearRangeSelect(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

GearRangeSelect::~GearRangeSelect() = default;

bool GearRangeSelect::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

// NON_MATCHING: codegen only. The original keeps the gear level and the threshold in stack slots
// and reloads them right before comparing; volatile is used here to reproduce those stack homes,
// because this build otherwise keeps both in registers and the frame ends up smaller. The only
// remaining difference is the call: the original tail-branches to changeChild, while this build
// calls it and then returns, which makes the function four bytes larger. The comparison and
// branches are identical.
void GearRangeSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    volatile s32 gear;
    volatile s32 threshold;
    if (auto* rideable = getActor()->getRideableUnchecked()) {
        gear = rideable->mASController.mRequestedGear == 0 ? rideable->mASController.mCurrentGear :
                                                             rideable->mASController.mRequestedGear;
        threshold = *mGearThreashold_s;
        if (gear >= threshold) {
            changeChild("高速ギア", params);
            return;
        }
    }
    changeChild("低速ギア", params);
}

// NON_MATCHING: codegen only. As in enter_, volatile reproduces the original's stack homes for the
// gear level and the threshold; only the stack slot offsets and the store/load order differ.
void GearRangeSelect::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed() || !child->isChangeable())
        return;

    if (*mCheckOnce_s)
        return;

    if (auto* rideable = getActor()->getRideableUnchecked()) {
        volatile s32 gear;
        volatile s32 threshold;
        gear = rideable->mASController.mRequestedGear == 0 ? rideable->mASController.mCurrentGear :
                                                             rideable->mASController.mRequestedGear;
        threshold = *mGearThreashold_s;
        if (gear >= threshold) {
            if (!isCurrentChild("高速ギア"))
                changeChild("高速ギア");
            return;
        }
    }

    if (!isCurrentChild("低速ギア"))
        changeChild("低速ギア");
}

void GearRangeSelect::leave_() {
    ksys::act::ai::Ai::leave_();
}

void GearRangeSelect::loadParams_() {
    getStaticParam(&mGearThreashold_s, "GearThreashold");
    getStaticParam(&mCheckOnce_s, "CheckOnce");
}

bool GearRangeSelect::isFinished() const {
    return getCurrentChild()->isFinished();
}

bool GearRangeSelect::isFailed() const {
    return getCurrentChild()->isFailed();
}

}  // namespace uking::ai
