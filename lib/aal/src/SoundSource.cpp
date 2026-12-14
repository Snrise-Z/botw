#include "aal/SoundSource.h"

#include <cfloat>
#include <cstddef>
#include <new>

#include <heap/seadHeap.h>
#include <math/seadMathCalcCommon.h>
#include <prim/seadPtrUtil.h>

#include "aal/Arbiter.h"
#include "aal/DeviceType.h"
#include "aal/Emitter.h"
#include "aal/Group.h"
#include "aal/ISpeakerBalanceSupplier.h"
#include "aal/Listener.h"
#include "aal/ListenerMgr.h"
#include "aal/MarkerController.h"
#include "aal/PlayingStateController.h"
#include "aal/Settings.h"
#include "aal/SimpleTimedFader.h"
#include "aal/SoundController.h"
#include "aal/SoundGroup.h"
#include "aal/SoundSourceUnifier.h"
#include "aal/SoundSourceUnifierSource.h"
#include "aal/SpatialCalcResult.h"
#include "aal/SpatialCalculator.h"
#include "aal/SpatialCalculatorPool.h"
#include "aal/SpatialPlayingParam.h"
#include "aal/SpatialPlayingParamPool.h"
#include "aal/SystemAccessor.h"

namespace aal {

namespace {

// Equivalent to sead::Mathf::min, written so the comparison matches the original.
f32 minValue(f32 a, f32 b) {
    return a >= b ? b : a;
}

}  // namespace

void SoundSource::initPlayer() {
    SoundController::initPlayer();
}

// NON_MATCHING: the constructor-body stores and the zeroing of the default-initialised tail
// members are scheduled in a different order; only instruction scheduling differs.
SoundSource::SoundSource() {
    mInitialized = false;
    mPlaySamplePosition = -1;
    mFadeCurveType = static_cast<FadeCurveType>(0);
    mFlags = 0;
    mPauseFlags = 0;
    mVirtualizedBy = 0;
    mPlayingTime = 0.0f;
    mState = State::None;
    mId = 0;
    mSampleLoopCount = 0;
    mStartSamplePos = 0;
    mStartDelayTime = 0.0f;
    mFadeInTime = 0.0f;
    mPriority = 1.0f;
    mVolumeScale = 1.0f;
    mInteriorNum = 0;
    mNumChannels = 0;
    mSoundGroup = nullptr;
    mComputedParam = nullptr;
    mComputedParamBuffer = nullptr;
    mPriorityScale = 1.0f;
    mPlayingStateController = nullptr;
    mFadeInFader = nullptr;
    mEmitter = nullptr;
    mSpeakerBalanceSupplier = nullptr;
    mChannelSpeakerNum[0] = 0;
    mChannelSpeakerNum[1] = 0;
    mChannelSpeakerNum[2] = 0;
    mChannelSpeakerNum[3] = 0;
    mChannelSpeakerNum[4] = 0;
    mChannelSpeakerNum[5] = 0;
    mChannelSpeakerNum[6] = 0;
    mChannelSpeakerNum[7] = 0;
}

SoundSource::~SoundSource() {
    finalize();
}

void SoundSource::initialize(sead::Heap* heap) {
    if (mInitialized)
        return;

    mPlayingStateController = new (heap, 8) PlayingStateController();
    if (mPlayingStateController != nullptr)
        mPlayingStateController->initialize(heap);

    mComputedParamBuffer = new (heap, 0x20) u8[0x40];
    mComputedParam = ::new (static_cast<void*>(mComputedParamBuffer)) SoundParam();

    mFadeInFader = new (heap, 8) SimpleTimedFader(1.0f);
    mMarkerController = new (heap, 8) MarkerController();

    reset();
    mInitialized = true;
}

void SoundSource::finalize() {
    if (!mInitialized)
        return;

    reset();

    if (mPlayingStateController != nullptr) {
        mPlayingStateController->finalize();
        delete mPlayingStateController;
        mPlayingStateController = nullptr;
    }
    if (mFadeInFader != nullptr) {
        delete mFadeInFader;
        mFadeInFader = nullptr;
    }
    if (mComputedParamBuffer != nullptr) {
        delete mComputedParamBuffer;
        mComputedParamBuffer = nullptr;
    }
    mComputedParam = nullptr;
    if (mMarkerController != nullptr) {
        delete mMarkerController;
        mMarkerController = nullptr;
    }

    mInitialized = false;
}

// NON_MATCHING: the flag/offset stores near the end are emitted in a different order; only
// instruction scheduling differs.
void SoundSource::reset() {
    freeSoundSourceUnifier_(-1.0f);
    mPriority = 0.0f;
    mPlayingStateController->stopForce();
    removeFromEmitter_();
    mState = State::Stopped;

    freeSoundSourceUnifier_(-1.0f);

    mFlags = 1;
    mPauseFlags = 0;
    mVirtualizedBy = 0;
    mPlayingTime = 0.0f;
    mDefaultParam.reset();
    mParam.reset();
    mComputedParam->reset();
    mDefaultParam.setDeviceVolume(DeviceType::TV, 1.0f);
    mDefaultParam.setBusVolume(BusType::Main, 1.0f);
    mChannelSpeakerNum[4] = 0;
    mChannelSpeakerNum[5] = 0;
    mChannelSpeakerNum[6] = 0;
    mChannelSpeakerNum[7] = 0;
    mPriority = 1.0f;
    mVolumeScale = 1.0f;
    mPriorityScale = 1.0f;
    mInteriorNum = 0;
    mNumChannels = 0;
    mChannelSpeakerNum[0] = 0;
    mChannelSpeakerNum[1] = 0;
    mChannelSpeakerNum[2] = 0;
    mChannelSpeakerNum[3] = 0;
    mStartDelayTime = 0.0f;
    mFadeInTime = 0.0f;
    mFadeCurveType = static_cast<FadeCurveType>(0);
    mTrackVolume[0] = 0xff;
    mTrackVolume[1] = 0xff;
    mTrackVolume[2] = 0xff;
    mTrackVolume[3] = 0xff;
    mTrackVolume[4] = 0xff;
    mTrackVolume[5] = 0xff;
    mTrackVolume[6] = 0xff;
    mTrackVolume[7] = 0xff;
    if (mPlayingStateController != nullptr)
        mPlayingStateController->reset();
    if (mFadeInFader != nullptr)
        mFadeInFader->setValueImmediate(1.0f);
    detachSoundGroup();
    removeFromEmitter_();
    mSpeakerBalanceSupplier = nullptr;
    if (mSpatialCalculator != nullptr) {
        SystemAccessor::getArbiter()->mSpatialCalculatorPool->free(mSpatialCalculator);
        mSpatialCalculator = nullptr;
    }
    if (mSpatialPlayingParam != nullptr) {
        SystemAccessor::getArbiter()->mSpatialPlayingParamPool->free(mSpatialPlayingParam);
        mSpatialPlayingParam = nullptr;
    }
    mSpatialSetting.reset();
    if (mMarkerController != nullptr)
        mMarkerController->reset();
    mPlaySamplePosition = -1;
    mSampleLoopCount = 0;
    mStartSamplePos = 0;
    mState = State::None;
}

// NON_MATCHING: the playing-controller state and the pause flags are held in different
// registers; only register allocation differs.
void SoundSource::calc() {
    if (!mInitialized)
        return;

    if (mPauseFlags == 0 && mState == State::Playing)
        beginToPlay_();

    if (mState >= State::PlayingActive && mState <= State::Stopping &&
        mPlayingStateController->mState == PlayingStateController::State::None) {
        mPriority = 0.0f;
        mPlayingStateController->stopForce();
        removeFromEmitter_();
        mState = State::Stopped;
    }

    if (mPauseFlags == 0)
        mPlayingStateController->preCalc();
    if (mPauseFlags == 0 || mState == State::Stopping)
        calcState_();

    if (mState == State::PlayingVirtualized)
        mPlayingTime += SystemAccessor::getSettings()->getFrameDelta();

    mPlayingStateController->calc();
}

void SoundSource::beginToPlay_() {
    mPlayingTime = 0.0f;
    if (!mSpatialSetting.isUnified()) {
        f32 priority = mPriority * mPriorityScale;
        SoundController* controller = mPlayingStateController->mSoundController;
        if (mSpatialPlayingParam != nullptr)
            priority *= mSpatialPlayingParam->mMaxGain;
        else if (mSpeakerBalanceSupplier != nullptr)
            priority *= mSpeakerBalanceSupplier->getPriorityReduction();
        controller->setChannelPriority(priority);

        if (mPlayingStateController->start((mFlags >> 2) & 1)) {
            if (mVirtualizedBy != 0) {
                mFlags &= ~0x4u;
                mPlayingStateController->virtualize();
            }
            if (mSpeakerBalanceSupplier != nullptr)
                aggregateAndClampParams_();
            if (mFadeInTime > 0.0f) {
                mFadeInFader->setValueImmediate(0.0f);
                mFadeInFader->moveTo(1.0f, mFadeInTime);
            }
            mState = static_cast<State>(4 - ((mFlags & 4) >> 2));
        } else {
            mPriority = 0.0f;
            mPlayingStateController->stopForce();
            removeFromEmitter_();
            mState = State::Stopped;
        }
    } else {
        if (mSoundSourceUnifierSource != nullptr) {
            mState = State::PlayingVirtualized;
        } else {
            mPriority = 0.0f;
            mPlayingStateController->stopForce();
            removeFromEmitter_();
            mState = State::Stopped;
        }
    }
}

// NON_MATCHING: the start-delay value is kept in a callee-saved register across the frame-delta
// call instead of being reloaded from the member; only register allocation differs.
void SoundSource::calcState_() {
    switch (mState) {
    case State::StartDelay: {
        if (mStartDelayTime > 0.0f)
            mStartDelayTime = mStartDelayTime - SystemAccessor::getSettings()->getFrameDelta();
        if (mStartDelayTime > 0.0f)
            return;
        mState = State::Playing;
        return;
    }
    case State::PlayingActive: {
        if ((mFlags & 1) != 0 || mPlayingTime == 0.0f)
            calcPlaying_();
        mFadeInFader->calc();
        break;
    }
    case State::StopRequested: {
        if ((mFlags & 1) != 0)
            calcPlaying_();
        if (mStartDelayTime > 0.0f)
            mStartDelayTime = mStartDelayTime - SystemAccessor::getSettings()->getFrameDelta();
        if (mStartDelayTime <= 0.0f)
            beginToStop_();
        break;
    }
    case State::Stopping: {
        if (mPauseFlags == 0)
            calcPlaying_();
        SimpleTimedFader* fader = mFadeInFader;
        if (fader == nullptr)
            return;
        if (mFadeInTime > 0.0f && fader->getValue() == fader->getTargetValue()) {
            mPriority = 0.0f;
            mPlayingStateController->stopForce();
            removeFromEmitter_();
            mState = State::Stopped;
            return;
        }
        fader->calc();
        if (mPauseFlags != 0)
            return;
        break;
    }
    default:
        return;
    }

    mPlayingTime += SystemAccessor::getSettings()->getFrameDelta();
}

// NON_MATCHING: the listener scan keeps the list end and the channel flags in different
// registers and the final priority call is reached through a different tail path; only register
// allocation and instruction scheduling differ.
void SoundSource::calcPlaying_() {
    aggregateAndClampParams_();

    if (mPlayingStateController->mSoundController->getState() != SoundController::State::None) {
        f32 volume = mComputedParam->getVolume();
        volume *= SystemAccessor::getSettings()->mVolumeScale;
        if (mSoundGroup != nullptr)
            volume *= mSoundGroup->mDuckingVolume;
        if (mFadeInFader != nullptr)
            volume *= SimpleTimedFader::toCurvedValue(mFadeCurveType, mFadeInFader->getValue());

        if (mNumChannels != 0) {
            volume *= mVolumeScale;
            for (s32 channel = 0; channel < mNumChannels; ++channel)
                updateMixBalance_(channel, volume);
        }

        updateBusVolume_();
        f32 pitch = mComputedParam->getPitch();
        if (mSpatialPlayingParam != nullptr)
            pitch *= mSpatialPlayingParam->mMaxPitch;
        mPlayingStateController->mSoundController->setPitch(pitch);

        f32 lpf = mComputedParam->getLpf();
        if (mSpatialCalculator != nullptr && mSpeakerBalanceSupplier == nullptr) {
            f32 reduction = FLT_MAX;
            s32 index = 0;
            ListenerMgr* listenerMgr = SystemAccessor::getListenerMgr();
            sead::ListNode* node = listenerMgr->mListenerList.firstNode();
            sead::ListNode* const end = listenerMgr->mListenerList.endNode();
            while (node != end) {
                if ((mSpatialCalculator->mSetting.mAreaActiveFlags & (1 << index)) != 0) {
                    Listener* listener = ListenerMgr::ListenerList::getListenerFromNode(node);
                    reduction = minValue(reduction, listener->mChannelVolume[1]);
                }
                node = node->next();
                ++index;
            }
            lpf += reduction;
        }
        if (mSpeakerBalanceSupplier != nullptr)
            lpf += mSpeakerBalanceSupplier->getLpf();
        if (lpf < 0.0f)
            lpf = 0.0f;
        else if (lpf > 1.0f)
            lpf = 1.0f;
        mPlayingStateController->mSoundController->setLpf(lpf);
        updateBiquadFilter_();
    }

    if ((mFlags & 0x8) != 0) {
        const s32 prev = mPlaySamplePosition;
        const s32 pos = mPlayingStateController->getPlayingSamplePos();
        mPlaySamplePosition = pos;
        if (pos >= 0 && pos < prev)
            ++mSampleLoopCount;
    }

    if (mMarkerController != nullptr)
        mMarkerController->calcMarker(mPlaySamplePosition, mSampleLoopCount);

    f32 priority = mPriority * mPriorityScale;
    SoundController* controller = mPlayingStateController->mSoundController;
    if (mSpatialPlayingParam != nullptr)
        priority *= mSpatialPlayingParam->mMaxGain;
    else if (mSpeakerBalanceSupplier != nullptr)
        priority *= mSpeakerBalanceSupplier->getPriorityReduction();
    controller->setChannelPriority(priority);
}

// NON_MATCHING: the fade-in time is reloaded after the emitter removal instead of being kept in
// a register; only register allocation differs.
void SoundSource::beginToStop_() {
    f32 fade = mFadeInTime;
    if (fade <= 0.0f)
        removeFromEmitter_();

    if (!mSpatialSetting.isUnified()) {
        if (fade >= 0.0f) {
            if (fade == 0.0f)
                mPlayingStateController->stopWithRelease();
            else if (mFadeInFader != nullptr)
                mFadeInFader->moveTo(0.0f, fade);
            mState = State::Stopping;
            return;
        }
    } else {
        freeSoundSourceUnifier_(fade);
    }

    mPriority = 0.0f;
    mPlayingStateController->stopForce();
    removeFromEmitter_();
    mState = State::Stopped;
}

// NON_MATCHING: the calculator and playback-parameter pointers are loaded in a different order;
// only register allocation and instruction scheduling differ.
void SoundSource::spatialCalc() {
    if (mState == State::None)
        return;
    if (mState == State::Stopped)
        return;

    bool flag = false;
    if (!mSpatialSetting.isUnified()) {
        if (mSpeakerBalanceSupplier != nullptr) {
            spatialCalcNormal_(false);
            return;
        }
        if (!mSpatialSetting.isPositioned())
            return;
        if (mSpatialCalculator != nullptr && mSpatialPlayingParam != nullptr) {
            spatialCalcNormal_(false);
            return;
        }
        if (mSpatialCalculator == nullptr) {
            mSpatialCalculator = SystemAccessor::getArbiter()->mSpatialCalculatorPool->alloc(
                mSpatialSetting.getSpatialCalculatorSetting(), mSpatialSetting.mForceNew);
            if (mSpatialCalculator == nullptr)
                return;
        }
        if (mSpatialPlayingParam == nullptr) {
            mSpatialPlayingParam = SystemAccessor::getArbiter()->mSpatialPlayingParamPool->alloc();
            if (mSpatialPlayingParam == nullptr)
                return;
        }
        spatialCalcNormal_(true);
        return;
    }

    if (!setupSpatialCalcUnified_(&flag))
        return;
    SpatialCalculator* calculator = mSpatialCalculator;
    if (calculator == nullptr)
        return;
    if (!flag && !mSpatialSetting.isPositionFollow())
        return;
    calculator->calc(mNumChannels != 0 && mChannelSpeakerNum[0] > 1);
}

bool SoundSource::setupSpatialCalcUnified_(bool* flag) {
    if (mSpatialCalculator != nullptr) {
        *flag = false;
        return true;
    }

    if (!mSpatialSetting.isPositioned()) {
        mPriority = 0.0f;
        mPlayingStateController->stopForce();
        removeFromEmitter_();
        mState = State::Stopped;
        return false;
    }

    mSpatialCalculator = SystemAccessor::getArbiter()->mSpatialCalculatorPool->alloc(
        mSpatialSetting.getSpatialCalculatorSetting(), mSpatialSetting.mForceNew);
    if (mSpatialCalculator == nullptr)
        return false;

    if (mSoundSourceUnifierSource == nullptr) {
        mSoundSourceUnifierSource = SystemAccessor::getSoundSourceUnifier()->allocSource(this);
        if (mSoundSourceUnifierSource == nullptr) {
            mPriority = 0.0f;
            mPlayingStateController->stopForce();
            removeFromEmitter_();
            mState = State::Stopped;
            return false;
        }
    }

    *flag = true;
    return true;
}

// NON_MATCHING: the listener pointer and the loop bookkeeping are held in different registers;
// only register allocation differs.
void SoundSource::spatialCalcNormal_(bool force) {
    SpatialCalculator* calculator = mSpatialCalculator;
    if (calculator == nullptr)
        return;
    if (!mSpatialSetting.isPositionFollow() && !force)
        return;

    if (calculator->calc(mNumChannels != 0 && mChannelSpeakerNum[0] > 1)) {
        virtualize(VirtualizedBy::Spatial, calculator->mDebuggerResult);
    } else if (!(mState >= State::Stopping && mState <= State::Stopped)) {
        if ((mVirtualizedBy & (1 << static_cast<u32>(VirtualizedBy::Spatial))) != 0) {
            mVirtualizedBy &= ~(1 << static_cast<u32>(VirtualizedBy::Spatial));
            if (mVirtualizedBy == 0)
                mPlayingStateController->unvirtualize();
        }
    }

    if (mSpatialPlayingParam != nullptr) {
        mSpatialPlayingParam->reset();
        const s32 num = mSpatialCalculator->getResultNum();
        for (s32 i = 0; i < num; ++i) {
            SpatialCalcResult* result = mSpatialCalculator->getResult(i);
            if (result->mIsValid)
                mSpatialPlayingParam->aggregate(i, *result);
        }
    }
}

void SoundSource::execOnDestroyWaveAsset(u64 assetId, u64 waveId, bool unknown1, bool unknown2) {
    if (mPlayingStateController->execOnDestroyWaveAsset(assetId, waveId, unknown1, unknown2)) {
        mPriority = 0.0f;
        mPlayingStateController->stopForce();
        removeFromEmitter_();
        mState = State::Stopped;
    }
}

s32 SoundSource::getChannelNum(s32 channel_index) const {
    if (channel_index < 0)
        return 0;
    if (mNumChannels <= channel_index)
        return 0;
    return mChannelSpeakerNum[channel_index];
}

// NON_MATCHING: the virtualisation-bit index is spilled to the stack and reloaded instead of
// being kept in a register; only register allocation differs.
bool SoundSource::virtualize(VirtualizedBy by, DebuggerResult result) {
    if (mState >= State::Stopping && mState <= State::Stopped)
        return false;

    const VirtualizeMode mode = mPlayingStateController->mVirtualizeMode;
    if (mode == VirtualizeMode::Disable)
        return false;

    if (mode == VirtualizeMode::Enable) {
        if (mState < State::Stopping || mState > State::Stopped) {
            if (mState > State::Playing) {
                mStartDelayTime = 0.0f;
                mFadeInTime = 0.0f;
                beginToStop_();
            } else {
                mPriority = 0.0f;
                mPlayingStateController->stopForce();
                removeFromEmitter_();
                mState = State::Stopped;
            }
        }
        return true;
    }

    const u8 oldMask = mVirtualizedBy;
    const u8 mask = static_cast<u8>(1u << static_cast<u32>(by));
    mVirtualizedBy = static_cast<u8>(oldMask | mask);
    if (oldMask != 0)
        return true;
    if (mask == 0)
        return true;
    mPlayingStateController->virtualize();
    return true;
}

// NON_MATCHING: the virtualisation-bit index is spilled to the stack and reloaded, and the mask
// is cleared with a bit-clear instead of an inverted-and; only register allocation and
// instruction selection differ.
void SoundSource::unvirtualize(VirtualizedBy by) {
    if (mState >= State::Stopping && mState <= State::Stopped)
        return;

    const u8 oldMask = mVirtualizedBy;
    mVirtualizedBy &= ~(1 << static_cast<u32>(by));
    if (oldMask != 0 && mVirtualizedBy == 0)
        mPlayingStateController->unvirtualize();
}

void SoundSource::stopForce() {
    freeSoundSourceUnifier_(-1.0f);
    mPriority = 0.0f;
    mPlayingStateController->stopForce();
    removeFromEmitter_();
    mState = State::Stopped;
}

void SoundSource::setTrackVolume(sead::BitFlag<u32> flags, f32 volume) {
    if (volume >= 0.0f && volume <= 1.0f) {
        const u8 value = static_cast<u8>(static_cast<s32>(volume * 255.0f));
        if (flags.isOnBit(0))
            mTrackVolume[0] = value;
        if (flags.isOnBit(1))
            mTrackVolume[1] = value;
        if (flags.isOnBit(2))
            mTrackVolume[2] = value;
        if (flags.isOnBit(3))
            mTrackVolume[3] = value;
        if (flags.isOnBit(4))
            mTrackVolume[4] = value;
        if (flags.isOnBit(5))
            mTrackVolume[5] = value;
        if (flags.isOnBit(6))
            mTrackVolume[6] = value;
        if (flags.isOnBit(7))
            mTrackVolume[7] = value;
    }
}

void SoundSource::detachSoundGroup() {
    if (mSoundGroup != nullptr) {
        mSoundGroup->removeSound(this);
        mSoundGroup = nullptr;
    }
}

void SoundSource::freeSoundSourceUnifier_(f32 fade_out_time) {
    if (mSoundSourceUnifierSource == nullptr)
        return;

    SoundSourceUnifier* unifier = SystemAccessor::getSoundSourceUnifier();
    if (unifier != nullptr)
        unifier->freeSource(mSoundSourceUnifierSource, fade_out_time);
    mSoundSourceUnifierSource = nullptr;
}

void SoundSource::removeFromEmitter_() {
    if (mEmitter == nullptr)
        return;

    if (mEmitterListNode.isLinked())
        mEmitter->removeSoundSource(this);
    mEmitter = nullptr;
}

}  // namespace aal
