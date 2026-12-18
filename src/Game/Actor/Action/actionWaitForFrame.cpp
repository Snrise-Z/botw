#include "Game/Actor/Action/actionWaitForFrame.h"

#include <controller/seadController.h>
#include "KingSystem/System/MaskController.h"
#include "KingSystem/System/Timer.h"

namespace uking::action {

WaitForFrame::WaitForFrame(const InitArg& arg) : ksys::act::ai::Action(arg) {}

WaitForFrame::~WaitForFrame() = default;

bool WaitForFrame::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void WaitForFrame::enter_(ksys::act::ai::InlineParamPack* params) {
    mFrameTimer = static_cast<f32>(*mFrame_d);

    if (*mValidInput_s == 1)
        mPadTrigMask = 0x0ff062ff;
}

void WaitForFrame::leave_() {
    ksys::act::ai::Action::leave_();
}

void WaitForFrame::loadParams_() {
    getStaticParam(&mValidInput_s, "ValidInput");
    getDynamicParam(&mFrame_d, "Frame");
}

// NON_MATCHING: on the path where the pad trigger clears the frame timer, the compiler forwards
// the stored zero into the following comparison and jumps straight to setFinished() instead of
// reloading the timer and comparing it again; the result is the same.
void WaitForFrame::calc_() {
    if (isFinished() || isFailed())
        return;

    ksys::Timer::update(&mFrameTimer, -1.0f);

    if (auto* mask_controller = MaskController::instance()) {
        if (auto* controller = mask_controller->getController(2)) {
            if (mPadTrigMask != 0 && controller->isTrig(mPadTrigMask))
                mFrameTimer = 0.0f;
        }
    }

    if (mFrameTimer <= 0.0f) {
        setFinished();
        mFlags.set(Flag::Changeable);
    }
}

}  // namespace uking::action
