#include "Game/Actor/Action/actionResetGimmick.h"

#include "Game/Scene/Resetter.h"

namespace uking::action {

ResetGimmick::ResetGimmick(const InitArg& arg) : ksys::act::ai::Action(arg) {}

ResetGimmick::~ResetGimmick() = default;

bool ResetGimmick::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

// NON_MATCHING: codegen only. The reset option is compared once and in 32-bit form instead of
// twice (the original also compares a 64-bit form of it for the boolean argument), and the
// parameter loads are scheduled after the singleton load instead of before it. The arguments
// passed to startReset are identical.
void ResetGimmick::enter_(ksys::act::ai::InlineParamPack* params) {
    const s32 reset_option = *mSystemResetOption_d;
    // The third reset option is a full reset: it also clears the gear manager's target list, and
    // the option itself is not forwarded to the resetter.
    const bool clear_gear_mgr_targets = reset_option == 3;
    Resetter::instance()->startReset(0, clear_gear_mgr_targets ? 0 : reset_option,
                                     mAdditionalResetActor_d, *mIsResetCamera_d,
                                     clear_gear_mgr_targets);
}

void ResetGimmick::leave_() {
    ksys::act::ai::Action::leave_();
}

void ResetGimmick::loadParams_() {
    getDynamicParam(&mSystemResetOption_d, "SystemResetOption");
    getDynamicParam(&mIsResetCamera_d, "IsResetCamera");
    getDynamicParam(&mAdditionalResetActor_d, "AdditionalResetActor");
}

void ResetGimmick::calc_() {
    if (isFinished() || isFailed())
        return;

    if (Resetter::instance()->finishedReset())
        setFinished();
}

}  // namespace uking::action
