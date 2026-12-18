#include "Game/Actor/Action/actionWarpPLAndResetGimmick.h"

#include "Game/Scene/Resetter.h"
#include "KingSystem/Event/evtManager.h"

namespace uking::action {

WarpPLAndResetGimmick::WarpPLAndResetGimmick(const InitArg& arg) : ksys::act::ai::Action(arg) {}

WarpPLAndResetGimmick::~WarpPLAndResetGimmick() = default;

bool WarpPLAndResetGimmick::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

// NON_MATCHING: the reset type argument is zeroed with a narrower move than the original; the value
// is identical.
void WarpPLAndResetGimmick::enter_(ksys::act::ai::InlineParamPack* params) {
    if (!Resetter::instance()->requestWarpResetToMapPosition(
            0, *mSystemResetOption_d, mStartPosName_d, mAdditionalResetActor_d, false)) {
        sead::FixedSafeString<128> event_name;
        sead::FixedSafeString<128> flow_path;
        ksys::evt::getActiveEventFlowPath(mActor, &event_name, &flow_path);
        setFailed();
    }
}

void WarpPLAndResetGimmick::leave_() {
    ksys::act::ai::Action::leave_();
}

void WarpPLAndResetGimmick::loadParams_() {
    getDynamicParam(&mSystemResetOption_d, "SystemResetOption");
    getDynamicParam(&mStartPosName_d, "StartPosName");
    getDynamicParam(&mAdditionalResetActor_d, "AdditionalResetActor");
}

void WarpPLAndResetGimmick::calc_() {
    if (isFinished() || isFailed())
        return;

    if (Resetter::instance()->finishedReset())
        setFinished();
}

}  // namespace uking::action
