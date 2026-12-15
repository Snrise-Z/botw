#include "KingSystem/System/UI/uiControl.h"

#include "KingSystem/System/UI/euiLayoutEx.h"

namespace ksys::ui {

// NON_MATCHING: the offset of the state machine's MessageReceiver sub-vtable inside its vtable
// group differs because the state machine's base classes do not declare their full virtual
// function set yet. The rest of the constructor, including every member initialisation, matches.
Control::Control(eui::LayoutEx* owner)
    : mListNode(), mMessageTransceiver(this), mAnimFlags(0), mState(0), mIsActive(true),
      mIsAnimating(false), mAnimatorIn(nullptr), mAnimatorOut(nullptr), mScreen(nullptr) {
    mName = owner->GetPane()->GetName();
    mLayout = owner;
    mAnimFlags = 0;
}

Control::~Control() {}

bool Control::requestOpen(bool param) {
    if (!mAnimatorIn)
        return false;

    if (mState == 0 || (static_cast<u32>(mState) - 2 < 5 && (mState - 2) % 2 == 0))
        mState = param ? 1 : 3;
    else if (static_cast<u32>(mState) - 1 < 5 && (mState - 1) % 2 == 0)
        return false;

    return true;
}

bool Control::requestClose(bool param) {
    if (!mAnimatorIn && !mAnimatorOut)
        return false;

    if (mState == 7 || (static_cast<u32>(mState) - 1 < 5 && (mState - 1) % 2 == 0))
        mState = param ? 2 : 4;
    else if (static_cast<u32>(mState) - 2 < 5 && (mState - 2) % 2 == 0)
        return false;

    return true;
}

}  // namespace ksys::ui
