#include "KingSystem/Framework/frmController.h"

#include <controller/seadControllerMgr.h>
#include <float.h>

#include "KingSystem/Framework/frmSeadController.h"

namespace ksys::frm {

namespace {

// Sentinel used to mark a stick value that has not been read from a controller yet.
const sead::Vector2f cInvalidStick(-FLT_MAX, -FLT_MAX);

}  // namespace

// NON_MATCHING: the invalid stick sentinel is materialised inline instead of being loaded from
// the shared read-only vector, and the vtable and flag stores are scheduled in a different order.
Controller::Input::Input()
    : _8(0), mFlags(0), mHold(0), mLeftAnalogTrigger(0), mRightAnalogTrigger(0), mState(0), _20(0),
      _24(0), mLeftStick(sead::Vector2f::zero), mRightStick(sead::Vector2f::zero) {
    for (auto& stick : _38)
        stick = cInvalidStick;
}

Controller::Input::~Input() {}

bool Controller::Input::initialize(const InitArg&) {
    return true;
}

// NON_MATCHING: the loops that look up the connected sead controllers are laid out in a different
// order than in the original, so the stick comparisons and the trailing state stores are
// scheduled differently.
void Controller::Input::calc(bool&) {
    auto* mgr = sead::ControllerMgr::instance();

    SeadController* controller = mgr->getControllerByOrderAs<SeadController*>(0);
    u32 state = 0;
    if (controller) {
        if (controller->isConnected()) {
            state = 1;
        } else {
            controller = mgr->getControllerByOrderAs<SeadController*>(1);
            if (controller && controller->isConnected())
                state = 2;
        }
    }

    u32 hold = 0;
    u32 pointer = 0;
    if (controller) {
        mState = state;
        hold = controller->getHoldMask();
        pointer = controller->isPointerOn() ? 1 : 0;
        mHold = hold;
        mLeftStick = controller->getLeftStick();
        mRightStick = controller->getRightStick();
        mLeftAnalogTrigger = controller->getLeftAnalogTrigger();
        mRightAnalogTrigger = controller->getRightAnalogTrigger();
        if (pointer)
            mFlags |= 0x2;
        else
            mFlags &= ~0x2u;
    } else {
        mState = 0;
    }

    // Accumulate the state of the first sead controller that is still connected.
    if (auto* first = mgr->getControllerByOrderAs<SeadController*>(0)) {
        mHold |= first->getHoldMask();
        if (first->isPointerOn())
            mFlags |= 0x2;
        if (mLeftStick.squaredLength() < first->getLeftStick().squaredLength())
            mLeftStick = first->getLeftStick();
        if (mRightStick.squaredLength() < first->getRightStick().squaredLength())
            mRightStick = first->getRightStick();
    }

    _20 = (hold & mHold & 0x8000) ? 2 : 0;
    _24 = pointer ? 2 : 0;
}

}  // namespace ksys::frm
