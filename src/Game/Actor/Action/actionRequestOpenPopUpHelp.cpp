#include "Game/Actor/Action/actionRequestOpenPopUpHelp.h"

#include "Game/UI/uiUtils.h"

namespace uking::action {

namespace {

/// Maps the action's HelpType parameter to the help type the UI knows. There is no UI help for
/// the value 12 in the middle of the parameter's range; the last parameter value (17) shares the
/// UI's final help type.
const s32 sUiHelpTypeByHelpType[] = {
    0,  1,  2,  3,  4, 5, 6, 7, 8, 9, 10, 11,  // 0-11
    -1,                                        // 12: unused
    13, 14, 15, 16,                            // 13-16
    21,                                        // 17
};

}  // namespace

RequestOpenPopUpHelp::RequestOpenPopUpHelp(const InitArg& arg) : ksys::act::ai::Action(arg) {}

RequestOpenPopUpHelp::~RequestOpenPopUpHelp() = default;

bool RequestOpenPopUpHelp::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

bool RequestOpenPopUpHelp::oneShot_() {
    if (!mHelpType_d)
        return false;

    const s32 help_type = *mHelpType_d;
    if (help_type < 0 || help_type > 17 || help_type == 12)
        return false;

    uking::ui::requestOpenPopUpHelp(sUiHelpTypeByHelpType[help_type]);
    return true;
}

void RequestOpenPopUpHelp::loadParams_() {
    getDynamicParam(&mHelpType_d, "HelpType");
}

}  // namespace uking::action
