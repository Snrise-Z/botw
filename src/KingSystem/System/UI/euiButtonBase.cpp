#include "KingSystem/System/UI/euiButtonBase.h"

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
