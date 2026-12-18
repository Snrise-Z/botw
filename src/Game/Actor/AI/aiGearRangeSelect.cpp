#include "Game/Actor/AI/aiGearRangeSelect.h"

#include "Game/Actor/actRideable.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

GearRangeSelect::GearRangeSelect(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

GearRangeSelect::~GearRangeSelect() = default;

bool GearRangeSelect::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

// NON_MATCHING: codegen only. The original materialises the gear level and the threshold in stack
// slots and reloads them right before comparing; this build keeps both in registers, which also
// makes the stack frame smaller. The control flow and the compared values are identical.
void GearRangeSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    if (auto* rideable = getActor()->getRideableUnchecked()) {
        const u8 gear = rideable->mASController.mRequestedGear == 0 ?
                            rideable->mASController.mCurrentGear :
                            rideable->mASController.mRequestedGear;
        if (gear >= *mGearThreashold_s) {
            changeChild("高速ギア", params);
            return;
        }
    }

    changeChild("低速ギア", params);
}

// NON_MATCHING: codegen only, same gear level/threshold stack slot difference as enter_.
void GearRangeSelect::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed() || !child->isChangeable())
        return;

    if (*mCheckOnce_s)
        return;

    if (auto* rideable = getActor()->getRideableUnchecked()) {
        const u8 gear = rideable->mASController.mRequestedGear == 0 ?
                            rideable->mASController.mCurrentGear :
                            rideable->mASController.mRequestedGear;
        if (gear >= *mGearThreashold_s) {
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
