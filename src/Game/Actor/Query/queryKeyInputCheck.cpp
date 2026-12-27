#include "Game/Actor/Query/queryKeyInputCheck.h"
#include <controller/seadControllerWrapperBase.h>
#include <evfl/Query.h>
#include "KingSystem/System/MaskController.h"

namespace uking::query {

KeyInputCheck::KeyInputCheck(const InitArg& arg) : ksys::act::ai::Query(arg) {}

KeyInputCheck::~KeyInputCheck() = default;

int KeyInputCheck::doQuery() {
    auto* mask_controller = MaskController::instance();
    bool retry = false;
    if (mPadTrigMask != 0) {
        auto* controller = mask_controller ? mask_controller->getController(2) : nullptr;
        if (!controller)
            retry = true;
        else if (controller->isTrig(mPadTrigMask))
            return 1;
    }

    if (mWrapperTrigMask != 0) {
        if (!mask_controller)
            retry = true;
        else if (mask_controller->getTouchControllerWrapper().isTrig(mWrapperTrigMask))
            return 1;
    }

    // Retry unavailable input sources only if no other source was triggered.
    if (retry)
        return doQuery();
    return 0;
}

void KeyInputCheck::loadParams(const evfl::QueryArg& arg) {
    loadInt(arg.param_accessor, "ValidInput");
    switch (*mValidInput) {
    case 0:
        mPadTrigMask = 0x623b;
        mWrapperTrigMask = 0;
        break;
    case 1:
        mPadTrigMask = 0;
        mWrapperTrigMask = 1;
        break;
    case 2:
        mPadTrigMask = 1;
        mWrapperTrigMask = 0;
        break;
    case 3:
        mPadTrigMask = 1;
        mWrapperTrigMask = 1;
        break;
    default:
        mPadTrigMask = 0x0fffffff;
        mWrapperTrigMask = 0;
        break;
    }
}

void KeyInputCheck::loadParams() {
    getDynamicParam(&mValidInput, "ValidInput");
}

}  // namespace uking::query
