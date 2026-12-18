#include "Game/Actor/Action/actionWaitForKeyInput.h"

#include <controller/seadControllerWrapperBase.h>
#include "KingSystem/System/MaskController.h"

namespace uking::action {

WaitForKeyInput::WaitForKeyInput(const InitArg& arg) : ksys::act::ai::Action(arg) {}

WaitForKeyInput::~WaitForKeyInput() = default;

bool WaitForKeyInput::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void WaitForKeyInput::enter_(ksys::act::ai::InlineParamPack* params) {
    switch (*mValidInput_d) {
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

void WaitForKeyInput::leave_() {
    ksys::act::ai::Action::leave_();
}

void WaitForKeyInput::loadParams_() {
    getDynamicParam(&mValidInput_d, "ValidInput");
}

void WaitForKeyInput::calc_() {
    if (isFinished() || isFailed())
        return;

    auto* mask_controller = MaskController::instance();

    if (mPadTrigMask != 0) {
        if (!mask_controller) {
            setFailed();
        } else if (auto* controller = mask_controller->getController(2)) {
            if (controller->isTrig(mPadTrigMask))
                setFinished();
        } else {
            setFailed();
        }
    }

    if (mWrapperTrigMask != 0) {
        if (!mask_controller) {
            setFailed();
        } else if (mask_controller->getTouchControllerWrapper().isTrig(mWrapperTrigMask)) {
            setFinished();
        }
    }

    if (isFinished() || isFailed())
        mFlags.set(Flag::Changeable);
}

}  // namespace uking::action
