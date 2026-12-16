#include "KingSystem/System/UI/euiBoxCursorMgr.h"

#include <controller/seadController.h>
#include <controller/seadControllerBase.h>
#include <prim/seadSafeString.h>

#include "KingSystem/System/UI/euiBoxCursorControl.h"
#include "KingSystem/System/UI/euiLayoutEx.h"
#include "KingSystem/System/UI/euiScreen.h"
#include "KingSystem/System/UI/euiScreenMgr.h"

namespace eui {

namespace {

/// The decide button (A).
constexpr u32 kDecideButton = 1u << sead::Controller::cPadIdx_A;

/// The buttons that move the box cursor in each direction: the directional button and the
/// matching left stick direction.
constexpr u32 kUpMask =
    (1u << sead::Controller::cPadIdx_Up) | (1u << sead::Controller::cPadIdx_LeftStickUp);
constexpr u32 kDownMask =
    (1u << sead::Controller::cPadIdx_Down) | (1u << sead::Controller::cPadIdx_LeftStickDown);
constexpr u32 kLeftMask =
    (1u << sead::Controller::cPadIdx_Left) | (1u << sead::Controller::cPadIdx_LeftStickLeft);
constexpr u32 kRightMask =
    (1u << sead::Controller::cPadIdx_Right) | (1u << sead::Controller::cPadIdx_LeftStickRight);

/// Returns the index of the control for the given target; unknown targets use the first control.
s32 getControlIndex_(DrawTarget target) {
    const s32 index = static_cast<s32>(target);
    return static_cast<u32>(index) < 2 ? index : 0;
}

}  // namespace

BoxCursorMgr::BoxCursorMgr()
    : mScreenMgr(nullptr), mAction(Action::None), mDrawTargetMask(0), mControls{nullptr, nullptr} {}

BoxCursorMgr::~BoxCursorMgr() {}

void BoxCursorMgr::setAction(Action action) {
    mAction = action;
}

void BoxCursorMgr::moveBoxCursor(const BoxCursorNode* node) {
    Screen* screen = node->mScreen;
    if (!screen)
        return;

    BoxCursorControl* control = mControls[getControlIndex_(screen->getDrawTarget())];
    if (!control)
        return;

    control->mReservedActiveNode = const_cast<BoxCursorNode*>(node);
    screen->mBoxCursorNode = const_cast<BoxCursorNode*>(node);
}

void BoxCursorMgr::update() {
    updateDrawTarget(DrawTarget::Tv);
    updateDrawTarget(DrawTarget::Drc);
}

// NON_MATCHING: the draw target is reloaded through a different pair of stack slots, the enable
// test is not truncated to eight bits, and the target handed to updateActiveNode is passed without
// re-clearing its upper bits; the control lookup, the enable and closed checks, the screen
// open/close calls and the decide call are identical.
void BoxCursorMgr::updateDrawTarget(DrawTarget target) {
    BoxCursorControl* control = mControls[getControlIndex_(target)];
    if (!control)
        return;

    Screen* screen = control->getLayout()->mScreen;

    if ((mDrawTargetMask & (1 << static_cast<s32>(target))) == 0) {
        if (!screen->isClosed()) {
            control->setActiveNode_(nullptr);
            screen->close(static_cast<Screen::CloseOption>(-1));
        }
        return;
    }

    if (screen->isClosed()) {
        control->updateActiveNode(target);
        if (!control->mActiveNode)
            return;
        screen->open(static_cast<Screen::OpenOption>(1));
    }

    if (mAction == Action::Decide || mAction == Action::RepeatDecide)
        control->decideNode(mAction == Action::RepeatDecide);
}

Screen* BoxCursorMgr::getActiveNodeScreen(DrawTarget target) {
    BoxCursorControl* control = mControls[getControlIndex_(target)];
    if (!control)
        return nullptr;
    return control->getActiveNodeScreen();
}

bool BoxCursorMgr::isEqualActiveNodePartsLayoutName(DrawTarget target,
                                                    const sead::SafeStringBase<char>& name) const {
    BoxCursorControl* control = mControls[getControlIndex_(target)];
    if (!control)
        return false;
    return control->isEqualActiveNodePartsLayoutName(name);
}

// NON_MATCHING: the byte load and store of the draw target mask are combined into one
// index-updating memory access instead of two plain indexed accesses; the bit computation and the
// set and clear of the mask bit are identical.
void BoxCursorMgr::setEnable(DrawTarget target, bool enable) {
    const s32 bit = 1 << static_cast<s32>(target);
    if (enable)
        mDrawTargetMask |= bit;
    else
        mDrawTargetMask &= ~bit;
}

// NON_MATCHING: the action picked by the button tests is selected at a narrower register width
// than in the original; the button tests and the resulting action are identical.
void BoxCursorMgr::setActionWithController(const sead::ControllerBase* controller) {
    Action action = Action::None;

    if (controller->isTrig(kDecideButton)) {
        action = Action::Decide;
    } else if (controller->isRepeat(kDecideButton)) {
        action = Action::RepeatDecide;
    } else if (controller->isTrigWithRepeat(kUpMask)) {
        action = Action::MoveUp;
    } else if (controller->isTrigWithRepeat(kDownMask)) {
        action = Action::MoveDown;
    } else if (controller->isTrigWithRepeat(kLeftMask)) {
        action = Action::MoveLeft;
    } else if (controller->isTrigWithRepeat(kRightMask)) {
        action = Action::MoveRight;
    }

    setAction(action);
}

void BoxCursorMgr::eraseNodeLinks(const BoxCursorNode* node) {
    mScreenMgr->eraseBoxCursorNodeFromRouteNodes(node);

    if (mControls[0])
        mControls[0]->clearActiveAndReservedActiveNode(node);
    if (mControls[1])
        mControls[1]->clearActiveAndReservedActiveNode(node);
}

void BoxCursorMgr::registerControl(DrawTarget target, BoxCursorControl* control) {
    mControls[getControlIndex_(target)] = control;
}

}  // namespace eui
