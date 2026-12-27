#include "aal/SoundSource.h"

#include <cfloat>
#include <cstddef>
#include <new>

#include <heap/seadHeap.h>
#include <math/seadMathCalcCommon.h>
#include <prim/seadPtrUtil.h>

#include <container/seadSafeArray.h>

#include "aal/Arbiter.h"
#include "aal/AssetType.h"
#include "aal/AudioMetaHeader.h"
#include "aal/AudioMetaInfo.h"
#include "aal/AuxBusMgr.h"
#include "aal/DeviceType.h"
#include "aal/Emitter.h"
#include "aal/Group.h"
#include "aal/GroupMgr.h"
#include "aal/Handle.h"
#include "aal/ISpeakerBalanceSupplier.h"
#include "aal/Interior.h"
#include "aal/Listener.h"
#include "aal/ListenerMgr.h"
#include "aal/MarkerController.h"
#include "aal/OutputDevice.h"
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
#include "aal/SpeakerBalanceCalculator.h"
#include "aal/SpeakerChannelVolume.h"
#include "aal/System.h"
#include "aal/SystemAccessor.h"

namespace aal {

namespace {

// Equivalent to sead::Mathf::min, written so the comparison matches the original.
f32 minValue(f32 a, f32 b) {
    return a >= b ? b : a;
}

const f32 cTrackVolumeScale = 1.0f / 255.0f;

inline const AudioMetaInfo* getMetaInfo(const void* data) {
    const AudioMetaHeader* header = static_cast<const AudioMetaHeader*>(data);
    return reinterpret_cast<const AudioMetaInfo*>(header->mInfoOffset +
                                                  reinterpret_cast<uintptr_t>(header));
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

// NON_MATCHING: the Enable-path and the bit-path basic blocks are laid out in the opposite order
// and the final state comparison is emitted in its dual form; only block layout and instruction
// scheduling differ.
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

void SoundSource::unvirtualize(VirtualizedBy by) {
    if (mState >= State::Stopping && mState <= State::Stopped)
        return;

    const u8 oldMask = mVirtualizedBy;
    mVirtualizedBy = oldMask & ~(1 << static_cast<s32>(by));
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

// NON_MATCHING: the meta-flag handler block is laid out inline instead of out of line and the
// track loops keep more values in callee-saved registers; only block layout and register
// allocation differ.
s32 SoundSource::setup(const AssetInfo& info, const SetupInfo* setupInfo) {
    if (!mInitialized)
        return 10;

    if (!System::instance()->isEnabled())
        return 2;

    if (setupInfo != nullptr)
        mSoundGroup = setupInfo->mSoundGroup;
    if (mSoundGroup == nullptr)
        mSoundGroup = SystemAccessor::getGroupMgr()->getDefaultGroup();

    if (mSoundGroup->mAllowEmitFlags.getDirect() != 0xff)
        return 3;

    const s32 result = mPlayingStateController->mSoundController->setAssetInfo(info);
    if (result > 0)
        return result;

    if (setupInfo != nullptr) {
        mSpeakerBalanceSupplier = static_cast<ISpeakerBalanceSupplier*>(setupInfo->mOverride);
        if (mSpeakerBalanceSupplier != nullptr)
            aggregateAndClampParams_();
        mFlags = setupInfo->mFlags;
    }

    mPlayingStateController->setReleaseTime(mSoundGroup->mReleaseTime);
    mVolumeScale = 1.0f;
    mPriorityScale = 1.0f;
    if ((mFlags & 1) == 0)
        mSpatialSetting.setPositionFollow(false);

    for (s32 i = 0; i < 8; ++i) {
        mChannelSpeakerType[i][0] = 4;
        mChannelSpeakerType[i][1] = 4;
    }

    const void* data = info.mReader.getData();
    const AudioMetaInfo* meta = data != nullptr ? getMetaInfo(data) : nullptr;
    if (meta != nullptr && (meta->mFlags & 0x8) != 0) {
        mChannelSpeakerType[0][0] = 0;
        mChannelSpeakerType[0][1] = 1;
        mChannelSpeakerType[1][0] = 4;
        mChannelSpeakerType[1][1] = 5;
        mChannelSpeakerType[2][0] = 2;
        mChannelSpeakerType[2][1] = 3;
    } else if (AssetType(info.mCategory) == AssetType::Stream && data != nullptr &&
               meta->mTrackNum >= 2) {
        for (s32 i = 0; i < meta->mTrackNum; ++i) {
            AssetInfo::StreamTrack track;
            info.getTrackParam(&track, i);
            const bool mono = track.channelCount < 2;
            mChannelSpeakerType[i][0] = mono ? 4 : 0;
            mChannelSpeakerType[i][1] = mono ? 4 : 1;
        }
    } else {
        bool mono;
        if (data == nullptr)
            mono = true;
        else
            mono = meta->mChannelNum < 2;
        mChannelSpeakerType[0][0] = mono ? 4 : 0;
        mChannelSpeakerType[0][1] = mono ? 4 : 1;
    }

    mNumChannels = 1;
    if (AssetType(info.mCategory) == AssetType::Stream) {
        if (data != nullptr)
            mNumChannels = meta->mTrackNum;
        else
            mNumChannels = 0;
    }

    if (AssetType(info.mCategory) == AssetType::Stream) {
        for (s32 i = 0; i < 8; ++i) {
            AssetInfo::StreamTrack track;
            info.getTrackParam(&track, i);
            mChannelSpeakerNum[i] = static_cast<u8>(track.channelCount);
        }
    } else {
        mChannelSpeakerNum[0] = data != nullptr ? meta->mChannelNum : 0;
    }

    if (mMarkerController != nullptr)
        mMarkerController->setup(this);

    mState = State::Playing;
    mSoundGroup->addSound(this);
    return 0;
}

void SoundSource::kill() {
    reset();
}

// NON_MATCHING: the stop-force and delayed-stop blocks are laid out in the opposite order (the
// original branches over the delayed-stop block, this build falls through it); only block layout
// differs.
void SoundSource::stop(f32 fade_out_time, f32 rate) {
    if (fade_out_time < 0.0f) {
        freeSoundSourceUnifier_(-1.0f);
    } else if (mState >= State::Stopping && mState <= State::Stopped) {
        return;
    } else if (mState > State::Playing) {
        mStartDelayTime = rate;
        mFadeInTime = fade_out_time;
        if (rate == 0.0f)
            beginToStop_();
        else
            mState = State::StopRequested;
        return;
    }

    mPriority = 0.0f;
    mPlayingStateController->stopForce();
    removeFromEmitter_();
    mState = State::Stopped;
}

void SoundSource::pause(bool paused, f32 fade_time) {
    pause(sead::BitFlag<u8>(0xff), paused, fade_time);
}

// NON_MATCHING: the paused and unpaused masks are materialised in different registers and the
// set and clear are emitted in the opposite order; only register allocation and instruction
// scheduling differ.
void SoundSource::pause(sead::BitFlag<u8> flags, bool paused, f32 fade_time) {
    const u8 old_pause_flags = mPauseFlags;
    mPauseFlags = paused ? static_cast<u8>(old_pause_flags | static_cast<u8>(flags)) :
                           static_cast<u8>(old_pause_flags & ~static_cast<u8>(flags));

    if (old_pause_flags == 0) {
        if (mPauseFlags == 0)
            return;
        if (mSpatialSetting.isUnified()) {
            if (mSoundSourceUnifierSource != nullptr)
                mSoundSourceUnifierSource->pause(true, fade_time);
        } else {
            mPlayingStateController->pause(true, fade_time);
        }
    } else {
        if (mPauseFlags != 0)
            return;
        if (mSpatialSetting.isUnified()) {
            if (mSoundSourceUnifierSource != nullptr)
                mSoundSourceUnifierSource->pause(false, fade_time);
        } else {
            mPlayingStateController->pause(false, fade_time);
        }
    }
}

bool SoundSource::isInnerPaused() const {
    if (mSpatialSetting.isUnified() && mSoundSourceUnifierSource != nullptr) {
        Handle handle = mSoundSourceUnifierSource->getTargetHandle();
        SoundSource* source = handle.getSoundSource();
        if (source != nullptr)
            return source->isInnerPaused();
    }

    if (mPlayingStateController != nullptr) {
        SoundController* controller = mPlayingStateController->mSoundController;
        if (controller != nullptr)
            return controller->isInnerPaused();
    }
    return false;
}

void SoundSource::startPrepared() {
    mPlayingStateController->mSoundController->startPrepared();
    mState = State::PlayingActive;
}

// NON_MATCHING: the early-out block is laid out inline instead of out of line and the delay time
// is compared with a different (equivalent) floating-point predicate; only block layout and
// instruction selection differ.
bool SoundSource::setStartDelayTime(f32 time) {
    if (time >= 0.0f && mState <= State::Playing) {
        mStartDelayTime = time;
        mState = time <= 0.0f ? State::Playing : State::StartDelay;
        return true;
    }
    return false;
}

// NON_MATCHING: the false-return block is laid out inline instead of out of line; only block
// layout differs.
bool SoundSource::setFadeInTime(f32 time) {
    if (time >= 0.0f && mState <= State::Playing) {
        mFadeInTime = time;
        return true;
    }
    return false;
}

bool SoundSource::setReleaseCurveType(FadeCurveType curve_type) {
    if (mState <= State::Playing) {
        mPlayingStateController->mSoundController->setFadeCurveType(curve_type);
        return true;
    }
    return false;
}

// NON_MATCHING: the result is kept in a callee-saved register and the Enable/Disable checks are
// emitted in the opposite order; only register allocation and instruction scheduling differ.
bool SoundSource::setVirtualizeMode(VirtualizeMode mode) {
    if (mState > State::Playing)
        return false;

    if ((mFlags & 1) == 0) {
        if (mode == VirtualizeMode::Enable) {
            mPlayingStateController->setVirtualizeMode(VirtualizeMode::Enable);
            return true;
        }
        if (mode == VirtualizeMode::Disable) {
            mPlayingStateController->setVirtualizeMode(VirtualizeMode::Disable);
            return true;
        }
        return false;
    }

    mPlayingStateController->setVirtualizeMode(mode);
    return true;
}

// NON_MATCHING: the time is clamped with the maxnum form of the maximum instead of the plain
// maximum and the false-return block is laid out inline; only instruction selection and block
// layout differ.
bool SoundSource::setReleaseTime(f32 time) {
    if (mState <= State::Playing) {
        if (time < 0.0f && mSoundGroup != nullptr)
            time = mSoundGroup->mReleaseTime;
        mPlayingStateController->setReleaseTime(sead::Mathf::max(time, 0.0f));
        return true;
    }
    return false;
}

void SoundSource::setChannelSpeakerType(s32 channel_index, s32 speaker_index,
                                        SpeakerChannel speaker) {
    if (channel_index < mNumChannels && speaker_index < getChannelNum(channel_index)) {
        const s32 ci = static_cast<u32>(channel_index) < 8 ? channel_index : 0;
        const s32 si = static_cast<u32>(speaker_index) < 2 ? speaker_index : 0;
        mChannelSpeakerType[ci][si] = static_cast<u8>(speaker);
    }
}

// NON_MATCHING: the false-return block is laid out inline and the playing controller is reloaded
// after the position store; only block layout and register allocation differ.
bool SoundSource::setStartSamplePos(s32 pos) {
    if (pos >= 0 && mState <= State::Playing) {
        mStartSamplePos = pos;
        mPlayingStateController->mSoundController->setStartSampleOffset(static_cast<u32>(pos));
        return true;
    }
    return false;
}

const AssetInfo* SoundSource::getAssetInfo() const {
    return mPlayingStateController->mSoundController->getAssetInfo();
}

void SoundSource::setIgnorePrefetch(bool ignore) {
    if (mState <= State::Playing)
        mPlayingStateController->mSoundController->setIgnorePrefetch(ignore);
}

bool SoundSource::setStreamRegionCallback(SoundController::StreamRegionCallback callback,
                                          void* param) {
    if (mState <= State::Playing) {
        mPlayingStateController->mSoundController->setStreamRegionCallback(callback, param);
        return true;
    }
    return false;
}

// NON_MATCHING: the state early-out block is laid out inline instead of out of line; only block
// layout differs.
bool SoundSource::setSpeakerBalanceSupplier(ISpeakerBalanceSupplier* supplier) {
    if (mState > State::Playing)
        return false;
    if (mSpeakerBalanceSupplier != nullptr)
        return false;
    mSpeakerBalanceSupplier = supplier;
    if (supplier != nullptr)
        aggregateAndClampParams_();
    return true;
}

bool SoundSource::prepare(bool flag) {
    if (mState <= State::Playing) {
        mFlags = flag ? static_cast<u16>(mFlags | 4u) : static_cast<u16>(mFlags & ~4u);
        return true;
    }
    return false;
}

void SoundSource::setInteriorNum(s32 interior_num) {
    (void)mState;
    mInteriorNum = static_cast<u16>(interior_num);
}

f32 SoundSource::getTrackVolume(s32 channel_index) const {
    if (static_cast<u32>(channel_index) < 8)
        return static_cast<f32>(mTrackVolume[channel_index]) * cTrackVolumeScale;
    return 0.0f;
}

void SoundSource::setPriority(f32 priority) {
    if (priority >= 0.0f && priority <= 1.0f)
        mPriority = priority;
}

bool SoundSource::isVirtualized() const {
    return mVirtualizedBy != 0;
}

// NON_MATCHING: the mask and the virtualisation flags are combined in the opposite register
// order; only register allocation and instruction scheduling differ.
bool SoundSource::isVirtualized(VirtualizedBy by) const {
    return (mVirtualizedBy & (1 << by)) != 0;
}

Handle SoundSource::getUnifiedSoundHandle() const {
    if (mSoundSourceUnifierSource != nullptr)
        return mSoundSourceUnifierSource->getTargetHandle();
    return Handle::cEmptyHandle;
}

// NON_MATCHING: the stack frame is only set up on the virtualised path and the handle words are
// loaded into different registers; only block layout and register allocation differ.
s32 SoundSource::getPlaySamplePosition() const {
    if (!isActive())
        return 0;
    if (mState != State::PlayingVirtualized)
        return mPlayingStateController->getPlayingSamplePos();

    Handle handle = mSoundSourceUnifierSource != nullptr ?
                        mSoundSourceUnifierSource->getTargetHandle() :
                        Handle::cEmptyHandle;
    SoundSource* source = handle.getSoundSource();
    if (source == nullptr)
        return 0;
    return source->getPlaySamplePosition();
}

// NON_MATCHING: the info-table lookup and the string-table call are scheduled differently and an
// extra callee-saved register is used; only register allocation and instruction scheduling
// differ.
const char* SoundSource::getAssetName() const {
    const AssetInfo* asset_info = getAssetInfo();
    if (asset_info == nullptr)
        return nullptr;

    const void* data = asset_info->mReader.getData();
    if (data == nullptr)
        return nullptr;
    const AudioMetaInfo* meta = getMetaInfo(data);
    const u32 string_offset = meta->mStringOffset;

    const char* string_table = asset_info->mReader.getStringTable();
    if (string_table == nullptr)
        return nullptr;
    return string_table + string_offset;
}

const sead::SafeString& SoundSource::getSoundGroupName() const {
    if (mSoundGroup != nullptr)
        return mSoundGroup->getObjName();
    return sead::SafeStringBase<char>::cEmptyString;
}

bool SoundSource::isLooped() const {
    const AssetInfo* asset_info = getAssetInfo();
    if (asset_info == nullptr)
        return false;
    return asset_info->mIsLoop;
}

bool SoundSource::canVirtualize() const {
    if (mPlayingStateController->mVirtualizeMode == VirtualizeMode::Disable)
        return false;
    return !mSpatialSetting.isUnified();
}

// NON_MATCHING: the two negative index checks are merged into a single sign test and the
// false-return blocks are laid out inline; only instruction selection and block layout differ.
s32 SoundSource::getChannelSpeakerType(s32 channel_index, s32 speaker_index) const {
    if (channel_index < 0)
        return 4;
    if (speaker_index < 0)
        return 4;
    if (speaker_index >= getChannelNum(channel_index))
        return 4;
    const s32 ci = static_cast<u32>(channel_index) < 8 ? channel_index : 0;
    const s32 si = static_cast<u32>(speaker_index) < 2 ? speaker_index : 0;
    return mChannelSpeakerType[ci][si];
}

f32 SoundSource::getFadeInTimeIfBeforePlaying() const {
    if (mState <= State::Playing)
        return mFadeInTime;
    return -1.0f;
}

SpatialCalcResult* SoundSource::getSpatialCalcResult(s32 index) const {
    if (mSpatialSetting.isUnified())
        return nullptr;
    if (mSpatialCalculator == nullptr)
        return nullptr;
    if (index >= mSpatialCalculator->getResultNum())
        return nullptr;
    return mSpatialCalculator->getResult(index);
}

f32 SoundSource::getAggregatedPriority() const {
    f32 priority = mPriority * mPriorityScale;
    if (mSpatialPlayingParam != nullptr)
        priority *= mSpatialPlayingParam->mMaxGain;
    else if (mSpeakerBalanceSupplier != nullptr)
        priority *= mSpeakerBalanceSupplier->getPriorityReduction();
    return priority;
}

// NON_MATCHING: the playing-state comparison is inverted and the begin-to-stop block is laid out
// inline instead of out of line; only block layout differs.
void SoundSource::execOnFinalizeEmitter() {
    if ((mFlags & 2) != 0) {
        if (mState < State::Stopping || mState >= State::PlayingVirtualized) {
            if (mState > State::Playing) {
                mStartDelayTime = 0.0f;
                beginToStop_();
            } else {
                mPriority = 0.0f;
                mPlayingStateController->stopForce();
                removeFromEmitter_();
                mState = State::Stopped;
            }
        }
    }
    mEmitter = nullptr;
}

bool SoundSource::isAttachedSound() const {
    return mPlayingStateController->mSoundController->getState() != SoundController::State::None;
}

void SoundSource::aggregateAndClampParams_() {
    SoundParam::aggregate(mComputedParam, mDefaultParam, mParam);
    if (mEmitter != nullptr) {
        SoundParam::aggregate(mComputedParam, mEmitter->mDefaultParam);
        if (mEmitter->isDebugMuted())
            mComputedParam->setVolume(0.0f);
    }
    if (mSoundGroup != nullptr)
        SoundParam::aggregate(mComputedParam, *mSoundGroup->mComputedParam);
    mComputedParam->clampExceptVolume();
    mComputedParam->clampMinBusVolume();
}

// NON_MATCHING: the original keeps the bus index in a stack slot and reloads the aux-bus volumes
// through it, while this build uses the constant offsets directly; only register allocation and
// instruction selection differ.
void SoundSource::updateBusVolume_() {
    SoundController* controller = mPlayingStateController->mSoundController;
    controller->setBusVolume(BusType::Main, mComputedParam->mBusVolume[0]);
    f32 bus_a = mComputedParam->mBusVolume[1];
    f32 bus_b = mComputedParam->mBusVolume[2];
    f32 bus_c = mComputedParam->mBusVolume[3];

    if (mSpeakerBalanceSupplier != nullptr || mSpatialPlayingParam != nullptr) {
        const f32 env_fx = mSpeakerBalanceSupplier != nullptr ?
                               mSpeakerBalanceSupplier->getEnvFxReduction() :
                               mSpatialPlayingParam->mMinLowPassFilter;
        if (env_fx >= 0.0f) {
            AuxBusMgr* aux_bus_mgr = AuxBusMgr::instance();
            f32 send = aux_bus_mgr->getMinEnvFxSend();
            if (env_fx > 0.0f)
                send += env_fx * (aux_bus_mgr->getMaxEnvFxSend() - send);
            switch (aux_bus_mgr->mEnvFxSendBus) {
            case BusType::AuxA:
                bus_a = sead::Mathf::clamp(bus_a + send, 0.0f, 1.0f);
                break;
            case BusType::AuxB:
                bus_b = sead::Mathf::clamp(bus_b + send, 0.0f, 1.0f);
                break;
            case BusType::AuxC:
                bus_c = sead::Mathf::clamp(bus_c + send, 0.0f, 1.0f);
                break;
            default:
                break;
            }
        }
    }

    controller->setBusVolume(BusType::AuxA, bus_a);
    controller->setBusVolume(BusType::AuxB, bus_b);
    controller->setBusVolume(BusType::AuxC, bus_c);
}

// NON_MATCHING: the listener scan uses different registers and a smaller stack frame; only
// register allocation differs.
void SoundSource::updateBiquadFilter_() {
    f32 filter = mComputedParam->mBiquadValue;
    if (mSpatialCalculator != nullptr && mSpeakerBalanceSupplier == nullptr) {
        f32 reduction = FLT_MAX;
        ListenerMgr* listener_mgr = SystemAccessor::getListenerMgr();
        sead::ListNode* node = listener_mgr->mListenerList.firstNode();
        sead::ListNode* const end = listener_mgr->mListenerList.endNode();
        s32 index = 0;
        while (node != end) {
            if ((mSpatialCalculator->mSetting.mAreaActiveFlags & (1 << index)) != 0) {
                Listener* listener = ListenerMgr::ListenerList::getListenerFromNode(node);
                reduction = minValue(reduction, listener->mChannelVolume[2]);
            }
            node = node->next();
            ++index;
        }
        filter += reduction;
    }

    if (mSpeakerBalanceSupplier != nullptr)
        filter += mSpeakerBalanceSupplier->getFilterReduction();
    else if (mSpatialPlayingParam != nullptr)
        filter += mSpatialPlayingParam->mMinHighPassFilter;

    filter = sead::Mathf::clamp(filter, 0.0f, 1.0f);
    mPlayingStateController->mSoundController->setBiquadFilter(mComputedParam->mBiquadType, filter);
}

namespace {

sead::SafeArray<SpeakerChannelVolume, 2> sSpeakerChannelVolumes;

}  // namespace

// NON_MATCHING: the scratch buffer is addressed directly instead of through a GOT entry and the
// loop conditions use the dual comparison form; only instruction selection and register
// allocation differ.
void SoundSource::updateMixBalance_(s32 channel_index, f32 volume) {
    sSpeakerChannelVolumes = sead::SafeArray<SpeakerChannelVolume, 2>{};
    sead::SafeArray<SpeakerChannelVolume, 1>* balance =
        reinterpret_cast<sead::SafeArray<SpeakerChannelVolume, 1>*>(&sSpeakerChannelVolumes);

    s32 speaker_num = 0;
    if (channel_index >= 0 && channel_index < mNumChannels)
        speaker_num = mChannelSpeakerNum[channel_index];

    if (mSpeakerBalanceSupplier == nullptr) {
        if (mSpatialPlayingParam == nullptr)
            updateMixBalanceUnpositional_(balance, channel_index, speaker_num);
        else
            updateMixBalancePositional_(balance, channel_index, speaker_num);
    } else {
        Settings* settings = SystemAccessor::getSettings();
        f32 gain = 0.0f;
        if (settings->mOutputDevice != nullptr) {
            f32 device_volume = mComputedParam->mDeviceVolume[DeviceType::TV];
            if (device_volume < 0.0f)
                device_volume = 1.0f;
            gain = settings->mOutputDevice->mVolumeScale * device_volume;
        }
        for (s32 i = 0; i < speaker_num; ++i) {
            mSpeakerBalanceSupplier->calcSpeakerBalance(&sSpeakerChannelVolumes.mBuffer[i],
                                                        DeviceType::TV, channel_index, i, gain);
        }
    }

    SoundController* controller = mPlayingStateController->mSoundController;
    const u32 output_line = controller->setOutputLine(balance, speaker_num);

    if (static_cast<u32>(channel_index) < 8) {
        const f32 track_volume = static_cast<f32>(mTrackVolume[channel_index]) * cTrackVolumeScale;
        for (s32 i = 0; i < speaker_num; ++i) {
            if (controller->checkDeviceEnabledOnOutputLine(DeviceType::TV, output_line))
                controller->setSpeakerBalance(sSpeakerChannelVolumes.mBuffer[i], DeviceType::TV, i,
                                              BusType::Main, 1u << channel_index,
                                              track_volume * volume);
        }
    }
}

f32 SoundSource::getCurrentFadeInOutVolume() const {
    return SimpleTimedFader::toCurvedValue(mFadeCurveType, mFadeInFader->getValue());
}

// NON_MATCHING: the inlined getChannelSpeakerType keeps a negative-index test that the original
// compiler proves redundant in the loop, and the speaker balance mode constant is materialised
// differently; only instruction selection and register allocation differ.
void SoundSource::updateMixBalancePositional_(sead::SafeArray<SpeakerChannelVolume, 1>* balance,
                                              s32 channel_index, s32 channel_num) {
    if (mSpatialPlayingParam == nullptr)
        return;

    Settings* settings = SystemAccessor::getSettings();
    if (settings == nullptr)
        return;

    const s32 listener_num = mSpatialPlayingParam->mNum;
    if (listener_num < 1)
        return;

    f32 lfe = mComputedParam->mLfe;

    for (s32 listener_index = 0; listener_index < listener_num; ++listener_index) {
        const s32 listener_id = mSpatialPlayingParam->getListenerIndex(listener_index);
        if (listener_id < 0)
            continue;

        Listener* listener = SystemAccessor::getListenerMgr()->getListener(listener_id);
        if (listener == nullptr)
            continue;

        OutputDevice* output_device = settings->mOutputDevice;
        if (output_device == nullptr)
            continue;

        const f32 spread =
            mSpatialPlayingParam->getSpread(listener_index) + mComputedParam->mSpread;

        Interior* interior = output_device->getCurrentInterior(mInteriorNum);
        f32 interior_size = 1.0f;
        if (interior != nullptr)
            interior_size = interior->getInteriorSizeAsInGameLength();

        const SpeakerBalanceMode balance_mode =
            settings->getCurrentSpeakerBalanceMode(DeviceType::TV);

        f32 device_volume = mComputedParam->mDeviceVolume[DeviceType::TV];
        const f32 channel_volume = listener->mChannelVolume[0];
        if (channel_volume >= 0.0f) {
            if (device_volume < 0.0f)
                device_volume = channel_volume;
            else
                device_volume *= channel_volume;
        }
        device_volume = sead::Mathf::clampMin(device_volume, 0.0f);

        const f32 listener_volume = listener->mVolume * device_volume;
        const f32 mix_volume = mSpatialPlayingParam->getVolume(listener_index) * listener_volume;

        if (mix_volume > 0.0f) {
            for (s32 i = 0; i < channel_num; ++i) {
                const s32 side = i % 2;
                const s32 angle_idx = mComputedParam->mAngleIdx +
                                      mSpatialPlayingParam->getAngleIdx(listener_index, side);
                const f32 distance = mSpatialPlayingParam->getDist2D(listener_index, side);

                f32 distance_ratio = 0.0f;
                if (interior_size > 0.0f) {
                    distance_ratio = 1.0f;
                    if (distance >= 0.0f)
                        distance_ratio = distance / interior_size;
                }

                const f32 volume = mix_volume * output_device->mVolumeScale;

                const SpeakerChannel speaker =
                    static_cast<SpeakerChannel>(getChannelSpeakerType(channel_index, i));
                if (speaker == SpeakerChannel::LFE)
                    lfe = 2.0f;

                SpeakerBalanceCalculator::calculate(
                    &balance->mBuffer[i], volume, angle_idx, distance_ratio, spread, lfe,
                    output_device->getCurrentInterior(mInteriorNum),
                    SpeakerBalanceCalculator::Mode::Add, balance_mode);
            }
        }
    }
}

// NON_MATCHING: the inlined getChannelSpeakerType keeps a negative-index test that the original
// compiler proves redundant in the loop, and the volume guard is emitted as two separate branches
// instead of one combined comparison; only instruction selection differs.
void SoundSource::updateMixBalanceUnpositional_(sead::SafeArray<SpeakerChannelVolume, 1>* balance,
                                                s32 channel_index, s32 channel_num) {
    Settings* settings = SystemAccessor::getSettings();
    if (settings == nullptr)
        return;

    OutputDevice* output_device = settings->mOutputDevice;
    if (output_device == nullptr)
        return;

    const SpeakerBalanceMode balance_mode = settings->getCurrentSpeakerBalanceMode(DeviceType::TV);
    const f32 device_volume = mComputedParam->mDeviceVolume[DeviceType::TV];
    const f32 spread = mComputedParam->mSpread;
    const u32 angle_base = mComputedParam->mAngleIdx;
    f32 lfe = mComputedParam->mLfe;

    if (device_volume <= 0.0f)
        return;

    for (s32 i = 0; i < channel_num; ++i) {
        const SpeakerChannel speaker =
            static_cast<SpeakerChannel>(getChannelSpeakerType(channel_index, i));
        if (speaker == SpeakerChannel::LFE)
            lfe = 2.0f;

        const s32 angle_idx =
            output_device->getSpeakerChannelAngleIdx(speaker, mInteriorNum) + angle_base;
        const f32 volume = device_volume * output_device->mVolumeScale;

        SpeakerBalanceCalculator::calculate(&balance->mBuffer[i], volume, angle_idx, 1.0f, spread,
                                            lfe, output_device->getCurrentInterior(mInteriorNum),
                                            SpeakerBalanceCalculator::Mode::Add, balance_mode);
    }
}

void SoundSource::execOnFianlizeSoundSourceUnifierSource() {
    if (mSoundSourceUnifierSource != nullptr) {
        mPriority = 0.0f;
        mPlayingStateController->stopForce();
        removeFromEmitter_();
        mState = State::Stopped;
    }
    mSoundSourceUnifierSource = nullptr;
}

}  // namespace aal
