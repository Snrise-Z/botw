#include "Game/Actor/AI/aiGolemSleepTypeSelect.h"

namespace uking::ai {

GolemSleepTypeSelect::GolemSleepTypeSelect(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

// NON_MATCHING: the original stores the class's vtable pointer at the start of the destructor
// even though the base destructor overwrites it right away; that redundant store is elided here.
GolemSleepTypeSelect::~GolemSleepTypeSelect() = default;

bool GolemSleepTypeSelect::isFailed() const {
    if (ksys::act::ai::Ai::isFailed())
        return true;
    return getCurrentChild()->isFailed();
}

bool GolemSleepTypeSelect::isFinished() const {
    return getCurrentChild()->isFinished();
}

bool GolemSleepTypeSelect::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void GolemSleepTypeSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    if (mGolemSleepType_m == "SleepForward_A")
        changeChild("仰向けA", params);
    else if (mGolemSleepType_m == "SleepForward_B")
        changeChild("仰向けB", params);
    else if (mGolemSleepType_m == "SleepBack_A")
        changeChild("うつ伏せA", params);
    else if (mGolemSleepType_m == "SleepBack_B")
        changeChild("うつ伏せB", params);
    else
        changeChild("仰向けA", params);
}

void GolemSleepTypeSelect::calc_() {}

void GolemSleepTypeSelect::leave_() {
    ksys::act::ai::Ai::leave_();
}

void GolemSleepTypeSelect::loadParams_() {
    getMapUnitParam(&mGolemSleepType_m, "GolemSleepType");
}

}  // namespace uking::ai
