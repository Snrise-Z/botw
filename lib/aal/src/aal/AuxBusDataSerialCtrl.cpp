#include "aal/AuxBusDataSerialCtrl.h"

#include <cstring>

namespace aal {

// NON_MATCHING: the compiler schedules the member-initialising stores after the vtable load instead
// of interleaving them with it; the stored values are identical.
AuxBusDataSerialCtrl::AuxBusDataSerialCtrl() : mFader(1.0f) {
    mEnabled = true;
    mFader.moveTo(1.0f, 0.0f);
}

AuxBusDataSerialCtrl::~AuxBusDataSerialCtrl() {
    if (mNext)
        mNext->execOnBusDisconnect();

    mIsConnected = false;
    mState = State::None;

    if (mNext)
        mNext->execOnBusDisconnect();

    mPendingSwap = false;
    mPendingNext = nullptr;
    mNext = nullptr;
}

void AuxBusDataSerialCtrl::calc() {
    mMutex.lock();
    AuxBusDataCtrl* next = mNext;
    mMutex.unlock();

    if (next != nullptr) {
        if (next->mState == State::Stopped) {
            if (mIsConnected) {
                mMutex.lock();
                mPendingNext = nullptr;
                mPendingSwap = true;
                mMutex.unlock();
            } else {
                if (mNext)
                    mNext->execOnBusDisconnect();

                mPendingSwap = false;
                mPendingNext = nullptr;
                mNext = nullptr;
            }
        }
        next->calc();
    }

    mFader.calc();
}

void AuxBusDataSerialCtrl::stop(f32 fade_time) {
    mState = State::Stopping;
    mFader.moveTo(0.0f, fade_time);
}

bool AuxBusDataSerialCtrl::execOnBusConnect() {
    mIsConnected = true;
    if (mNext)
        return mNext->execOnBusConnect();

    mFader.moveTo(1.0f, 0.0f);
    mState = State::Connected;
    return true;
}

void AuxBusDataSerialCtrl::execOnBusDisconnect() {
    if (mNext)
        mNext->execOnBusDisconnect();

    mIsConnected = false;
    mState = State::None;
}

void AuxBusDataSerialCtrl::clearBusData_(s32 channel, void** buffers, s32 size) {
    for (s32 i = 0; i < channel; ++i)
        memset(buffers[i], 0, size * sizeof(s32));
}

void AuxBusDataSerialCtrl::scaleBusData_(s32 channel, void** buffers, s32 size, f32 gain) {
    if (channel <= 0 || size <= 0)
        return;

    for (s32 i = 0; i < channel; ++i) {
        s32* samples = static_cast<s32*>(buffers[i]);
        for (s32 j = 0; j < size; ++j)
            samples[j] = static_cast<s32>(gain * static_cast<f32>(samples[j]));
    }
}

// NON_MATCHING: the compiler tests the Stopping state before the Stopped state and threads the two
// fader-value comparisons into a single branch, and it allocates the buffer-loop registers
// differently; the values computed and the calls made are identical.
void AuxBusDataSerialCtrl::updateBusData(s32 channel, void** buffers, s32 size, SampleFormat format,
                                         f32 gain, DeviceType device) {
    if (mState == State::Stopped) {
        clearBusData_(channel, buffers, size);
        return;
    }

    if (mState != State::Stopping) {
        mMutex.lock();
        if (mPendingSwap) {
            if (mNext)
                mNext->execOnBusDisconnect();

            AuxBusDataCtrl* pending = mPendingNext;
            mPendingNext = nullptr;
            mNext = pending;
            mPendingSwap = false;
            if (mNext)
                mNext->execOnBusConnect();
        }
        mMutex.unlock();
    }

    if (!mEnabled) {
        clearBusData_(channel, buffers, size);
        return;
    }

    if (mNext)
        mNext->updateBusData(channel, buffers, size, format, gain, device);

    if (mState == State::Stopping) {
        f32 value = mFader.getValue();
        if (value != 1.0f) {
            if (value == 0.0f)
                clearBusData_(channel, buffers, size);
            else
                scaleBusData_(channel, buffers, size, value);
        }

        if (value == 0.0f)
            mState = State::Stopped;
    }
}

}  // namespace aal
