#include "aal/PlayingStateController.h"

#include <new>

#include <basis/seadNew.h>
#include <heap/seadHeap.h>
#include <prim/seadScopedLock.h>

#include "aal/AssetInfo.h"
#include "aal/Settings.h"
#include "aal/SoundController.h"
#include "aal/SystemAccessor.h"

namespace aal {

PlayingStateController::PlayingStateController()
    : mSoundController(nullptr), mState(State::None), mVirtualizeMode(VirtualizeMode::Enable),
      mIsPaused(false), mReleaseTime(0.0f), mRestartFadeTime(0.0f), mVirtualPlayingPos(0.0f) {}

PlayingStateController::~PlayingStateController() {
    finalize();
}

void PlayingStateController::initialize(sead::Heap* heap) {
    mSoundController = new (heap, 8) SoundController();
    if (mSoundController != nullptr)
        mSoundController->initialize(heap);
}

void PlayingStateController::finalize() {
    if (mSoundController != nullptr) {
        mSoundController->finalize();
        delete mSoundController;
        mSoundController = nullptr;
    }
}

void PlayingStateController::reset() {
    if (mSoundController != nullptr)
        mSoundController->reset();

    mState = State::None;
    mVirtualizeMode = VirtualizeMode::Enable;
    mIsPaused = false;
    mReleaseTime = 0.0f;
    mRestartFadeTime = 0.0f;
    mVirtualPlayingPos = 0.0f;
}

void PlayingStateController::setReleaseTime(f32 time) {
    if (time >= 0.0f)
        mReleaseTime = time;
}

void PlayingStateController::setVirtualizeMode(VirtualizeMode mode) {
    mVirtualizeMode = mode;
}

bool PlayingStateController::start(bool flag) {
    if (mSoundController == nullptr)
        return false;

    mSoundController->release(0.0f);
    if (!mSoundController->start(0.0f, flag))
        return false;

    mState = State::Playing;
    return true;
}

// NON_MATCHING: the compiler turns the release time check into a conditional select instead of
// the original branch; every instruction is otherwise identical.
void PlayingStateController::stopWithRelease() {
    const f32 releaseTime = mReleaseTime;

    mCS.lock();
    if (mSoundController != nullptr) {
        mSoundController->release(releaseTime);
        if (releaseTime != 0.0f)
            mState = State::Releasing;
        else
            mState = State::None;
    } else {
        mState = State::None;
    }
    mVirtualPlayingPos = 0.0f;
    mIsPaused = false;
    mCS.unlock();
}

void PlayingStateController::stopForce() {
    mCS.lock();
    if (mSoundController != nullptr)
        mSoundController->release(0.0f);
    mState = State::None;
    mVirtualPlayingPos = 0.0f;
    mIsPaused = false;
    mCS.unlock();
}

void PlayingStateController::preCalc() {
    if (mState != State::Unvirtualized)
        return;

    restart_(static_cast<u32>(mVirtualPlayingPos), mRestartFadeTime);
}

bool PlayingStateController::restart_(u32 start_sample_offset, f32 fade_time) {
    if (mSoundController == nullptr)
        return false;

    mCS.lock();
    if (mState != State::Unvirtualized) {
        mCS.unlock();
        return false;
    }

    mSoundController->setStartSampleOffset(start_sample_offset);
    const bool result = mSoundController->start(fade_time, false);
    if (result) {
        mState = State::Playing;
        if (mIsPaused && mSoundController != nullptr) {
            mSoundController->pause(true, 0.0f);
            mIsPaused = true;
        }
    } else {
        sead::ScopedLock<sead::CriticalSection> lock(&mCS);
        if (mSoundController != nullptr)
            mSoundController->release(0.0f);
        mState = State::None;
        mVirtualPlayingPos = 0.0f;
        mIsPaused = false;
    }
    mCS.unlock();
    return result;
}

// NON_MATCHING: the compiler folds the two play state range checks into a single subtract and
// compare instead of the original two comparisons.
void PlayingStateController::calc() {
    if (mSoundController == nullptr)
        return;

    mSoundController->calc();

    if (mState >= State::Playing && mState <= State::Releasing) {
        if (mSoundController->getState() == SoundController::State::None)
            mState = State::None;
    }

    updateVirtualPlayingPos_();
}

// NON_MATCHING: the loop end test uses the unordered form of the float less-than branch, so NaN
// takes the opposite path; every other instruction is identical.
void PlayingStateController::updateVirtualPlayingPos_() {
    if (mState != State::Virtualized)
        return;
    if (mVirtualizeMode != VirtualizeMode::AutoKeepPosition)
        return;
    if (mSoundController == nullptr)
        return;
    if (mIsPaused)
        return;

    const AssetInfo* assetInfo = mSoundController->getAssetInfo();
    if (assetInfo == nullptr)
        return;

    AssetInfo::LoopInfo loopInfo;
    if (!assetInfo->getLoopInfo(&loopInfo))
        return;

    mVirtualPlayingPos += SystemAccessor::getSettings()->getFrameDelta() *
                          static_cast<f32>(assetInfo->mReader.getSampleRate());
    if (mVirtualPlayingPos < static_cast<f32>(loopInfo.loopEnd))
        return;

    if (loopInfo.isLoop) {
        const f32 loopLength = static_cast<f32>(loopInfo.loopEnd - loopInfo.loopStart);
        do {
            mVirtualPlayingPos -= loopLength;
        } while (mVirtualPlayingPos >= static_cast<f32>(loopInfo.loopEnd));
        return;
    }

    mCS.lock();
    if (mSoundController != nullptr)
        mSoundController->release(0.0f);
    mState = State::None;
    mVirtualPlayingPos = 0.0f;
    mIsPaused = false;
    mCS.unlock();
}

// NON_MATCHING: the compiler keeps the play state in a register instead of reloading it after the
// lock, and turns the release time check into a conditional select instead of a branch.
bool PlayingStateController::virtualize() {
    mCS.lock();
    if (mState == State::Unvirtualized) {
        mState = State::Virtualized;
        mCS.unlock();
        return true;
    }

    const State state = mState;
    mCS.unlock();
    if (state != State::Playing)
        return false;

    if (mVirtualizeMode == VirtualizeMode::Disable)
        return false;

    if (mVirtualizeMode == VirtualizeMode::Enable) {
        const f32 releaseTime = mReleaseTime;
        mCS.lock();
        if (mSoundController != nullptr) {
            mSoundController->release(releaseTime);
            if (releaseTime != 0.0f)
                mState = State::Releasing;
            else
                mState = State::None;
        } else {
            mState = State::None;
        }
        mVirtualPlayingPos = 0.0f;
        mIsPaused = false;
        mCS.unlock();
        return true;
    }

    if (mSoundController != nullptr) {
        if (mVirtualizeMode == VirtualizeMode::Auto) {
            mSoundController->release(mReleaseTime);
            mVirtualPlayingPos = 0.0f;
        } else {
            const s32 samplePos = mSoundController->getPlayingSamplePos();
            if (samplePos < 0) {
                mVirtualPlayingPos = 0.0f;
            } else {
                mSoundController->release(mReleaseTime);
                mVirtualPlayingPos = static_cast<f32>(samplePos);
            }
        }
    }

    mCS.lock();
    if (mState == State::Playing)
        mState = State::Virtualized;
    mCS.unlock();
    return true;
}

void PlayingStateController::unvirtualize() {
    mCS.lock();
    if (mState == State::Virtualized) {
        if (mVirtualizeMode == VirtualizeMode::Auto)
            mVirtualPlayingPos = 0.0f;
        mState = State::Unvirtualized;
    }
    mCS.unlock();
}

void PlayingStateController::pause(bool paused, f32 fade_time) {
    if (mSoundController != nullptr) {
        mSoundController->pause(paused, fade_time);
        mIsPaused = paused;
    }
}

s32 PlayingStateController::getPlayingSamplePos() const {
    if (mState == State::None)
        return -1;
    if (mState == State::Virtualized)
        return static_cast<s32>(mVirtualPlayingPos);
    if (mSoundController == nullptr)
        return -1;

    return mSoundController->getPlayingSamplePos();
}

// NON_MATCHING: the compiler folds the play state check into a greater-than and the stop condition
// into a branchless select instead of the original branches.
bool PlayingStateController::execOnDestroyWaveAsset(u64 assetId, u64 waveId, bool unknown1,
                                                    bool unknown2) {
    const AssetInfo* assetInfo = mSoundController->getAssetInfo();
    if (assetInfo == nullptr)
        return false;

    const uintptr_t data = reinterpret_cast<uintptr_t>(assetInfo->mData);
    if (data < assetId || assetId + waveId <= data)
        return false;

    if (mState >= State::Virtualized || (assetInfo->mIsLoop && unknown2) || unknown1) {
        mCS.lock();
        if (mSoundController != nullptr)
            mSoundController->release(0.0f);
        mState = State::None;
        mVirtualPlayingPos = 0.0f;
        mIsPaused = false;
        mCS.unlock();
        return true;
    }

    return false;
}

}  // namespace aal
