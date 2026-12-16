#include "KingSystem/System/UI/euiButtonBase.h"

#include "KingSystem/System/UI/euiButtonGroup.h"
#include "KingSystem/System/UI/euiLayoutEx.h"
#include "KingSystem/System/UI/euiScreen.h"

namespace eui {

const char* ButtonBase::getClassName() const {
    return "ButtonBase";
}

ButtonBase::ButtonBase()
    : mLink(), mState(State::Off), mSoundProperty(0),
      mFlags(Flag_On | Flag_Off | Flag_Down | Flag_Cancel | Flag_Active), mStateQueueSize(0),
      mTag(0) {}

ButtonBase::~ButtonBase() {}

void ButtonBase::ForceOff() {
    mStateQueueSize = 0;
    ForceChangeState(State::Off);
}

void ButtonBase::ForceOn() {
    mStateQueueSize = 0;
    ForceChangeState(State::On);
}

void ButtonBase::ForceDown() {
    mStateQueueSize = 0;
    ForceChangeState(State::Down);
}

void ButtonBase::Update(f32) {
    processRequest();

    switch (mState) {
    case State::OnStart:
        if (!UpdateOn())
            return;
        FinishOn();
        processRequest();
        break;
    case State::OffStart:
        if (!UpdateOff())
            return;
        FinishOff();
        processRequest();
        break;
    case State::DownStart:
        if (!UpdateDown())
            return;
        FinishDown();
        processRequest();
        break;
    case State::Cancel:
        if (!UpdateCancel())
            return;
        FinishCancel();
        processRequest();
        break;
    default:
        return;
    }
}

void ButtonBase::SetActive(bool active) {
    mFlags = active ? (mFlags | Flag_Active) : (mFlags & ~Flag_Active);
}

// NON_MATCHING: the compiler expands the front insertion of the active button list as the
// mirrored link sequence (it relinks through the head of the list instead of the previous link
// of the button), schedules the queue size store after the link check and instantiates the
// "queue is full" test as a comparison of the queue size against four instead of three.
void ButtonBase::On() {
    if ((mFlags & Flag_On) == 0 || !IsActive())
        return;
    addRequest(Request::On);
}

// NON_MATCHING: see On().
void ButtonBase::Off() {
    if ((mFlags & Flag_Off) == 0)
        return;
    addRequest(Request::Off);
}

// NON_MATCHING: see On().
void ButtonBase::Down() {
    if ((mFlags & Flag_Down) == 0 || !IsActive())
        return;
    addRequest(Request::Down);
}

// NON_MATCHING: see On().
void ButtonBase::Cancel() {
    if ((mFlags & Flag_Cancel) == 0)
        return;
    addRequest(Request::Cancel);
}

void ButtonBase::addRequest(Request request) {
    const u8 value = static_cast<u8>(request);

    // A request that is already queued drops every request that was queued after it, and the new
    // queue size is the position right behind the request that ends the search.
    s32 i = 0;
    for (;;) {
        if (i >= mStateQueueSize) {
            if (mStateQueueSize > 3)
                break;
            mStateQueue[mStateQueueSize] = value;
            i = mStateQueueSize + 1;
            break;
        }
        const u8 queued = mStateQueue[i];
        ++i;
        if (queued == value)
            break;
    }
    mStateQueueSize = i;

    // The screen only updates the buttons that are in the active button list of its group.
    if (!mLink.IsLinked())
        mLayout->mScreen->getButtonGroup()->AddActiveButton(*this);
}

bool ButtonBase::ProcessOn() {
    bool accepted = true;
    switch (mState) {
    case State::Off:
    case State::OffStart:
        StartOn();
        ChangeState(State::OnStart);
        break;
    case State::DownStart:
    case State::Cancel:
        accepted = false;
        break;
    default:
        break;
    }
    return accepted;
}

bool ButtonBase::ProcessOff() {
    bool accepted = true;
    switch (mState) {
    case State::OnStart:
    case State::On:
    case State::Down:
        StartOff();
        ChangeState(State::OffStart);
        break;
    case State::DownStart:
        accepted = false;
        break;
    default:
        break;
    }
    return accepted;
}

bool ButtonBase::ProcessDown() {
    switch (mState) {
    case State::Off:
    case State::OffStart:
        StartOn();
        ChangeState(State::OnStart);
        return false;
    case State::On:
        StartDown();
        ChangeState(State::DownStart);
        return true;
    case State::OnStart:
    case State::Cancel:
        return false;
    default:
        return true;
    }
}

// NON_MATCHING: the compiler lays the remaining-state check out before the state-changing block
// instead of after it and forms the boolean result directly instead of materializing the true
// value first.
bool ButtonBase::ProcessCancel() {
    if (mState == State::Down) {
        StartCancel();
        ChangeState(State::Cancel);
        return true;
    }
    return mState != State::DownStart;
}

bool ButtonBase::UpdateOn() {
    return true;
}

bool ButtonBase::UpdateOff() {
    return true;
}

bool ButtonBase::UpdateDown() {
    return true;
}

bool ButtonBase::UpdateCancel() {
    return true;
}

void ButtonBase::StartOn() {}

void ButtonBase::StartOff() {}

void ButtonBase::StartDown() {}

void ButtonBase::StartCancel() {}

void ButtonBase::FinishOn() {
    ChangeState(State::On);
}

void ButtonBase::FinishOff() {
    ChangeState(State::Off);
}

void ButtonBase::FinishDown() {
    ChangeState(State::Down);
}

void ButtonBase::FinishCancel() {
    ChangeState(State::Off);
}

void ButtonBase::ChangeState(State state) {
    mState = state;
}

void ButtonBase::ForceChangeState(State state) {
    mState = state;
}

bool ButtonBase::IsDowning() const {
    if (mState == State::DownStart || mState == State::Down)
        return true;

    for (s32 i = 0; i < mStateQueueSize; ++i) {
        if (mStateQueue[i] == static_cast<u8>(Request::Down))
            return true;
    }
    return false;
}

}  // namespace eui
