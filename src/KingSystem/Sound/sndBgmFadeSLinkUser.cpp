#include "KingSystem/Sound/sndBgmFadeSLinkUser.h"

#include "KingSystem/Sound/sndBgmPriorityList.h"
#include "KingSystem/Sound/sndSound.h"

namespace ksys::snd {

void removeBgmFromPriorityList(BgmFadeSLinkUser* user) {
    if (auto* list = getBgmPriorityList())
        list->remove(user);
}

void BgmFadeSLinkUser::requestStart() {
    if (mState == State::Idle && mAllowStateChange)
        mState = State::StartRequested;
}

void BgmFadeSLinkUser::stop(f32 fade_sec) {
    if (mState == State::Idle)
        return;

    stopInstances(fade_sec);
    resetState();
}

void BgmFadeSLinkUser::updatePriorityState(bool won, const sead::SafeString& other_category) {
    switch (mState) {
    case State::StartRequested:
        if (won) {
            mPlayingTime = 0.0f;
            mLastWinTime = 0.0f;
            mAllowStateChange = false;
            onPlayStart();
            mAllowStateChange = true;
            mPriorityFader.setValueImmediate(1.0f);
            mState = State::Playing;
        } else {
            mState = State::WaitingToStart;
        }
        break;
    case State::WaitingToStart:
    case State::WaitingToResume:
        updateWaiting(won, other_category);
        break;
    case State::Playing:
        updatePlaying(won, other_category);
        break;
    case State::FadingOut:
        updateFadingOut(won);
        break;
    default:
        return;
    }

    if (mState == State::Playing || mState == State::FadingOut) {
        mPlayingTime += getSoundFrameDelta();
        calcPlaying();
    }
}

f32 BgmFadeSLinkUser::getVolume() const {
    return mPriorityFader.getValue() * getFadedVolume();
}

void BgmFadeSLinkUser::calc() {
    mPriorityFader.calc();
    BgmSLinkUser::calc();
    if (getNumInstances() == 0)
        mForcedStop = false;
}

void BgmFadeSLinkUser::forceStop(f32 fade_sec) {
    if (mState == State::FadingOut)
        mPriorityFader.moveTo(0.0f, mPriorityFader.getValue() * fade_sec);
    else
        stopInstances(fade_sec);

    mForcedStop = true;
}

void BgmFadeSLinkUser::resetState() {
    if (mState != State::Idle && mAllowStateChange)
        mState = State::Idle;
}

s32 BgmFadeSLinkUser::getPriority() const {
    return mForceTopPriority ? 999 : mCategoryPriority;
}

}  // namespace ksys::snd
