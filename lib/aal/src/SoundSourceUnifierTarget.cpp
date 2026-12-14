#include "aal/SoundSourceUnifierTarget.h"

#include <cstddef>

#include "aal/Emitter.h"
#include "aal/Group.h"
#include "aal/Handle.h"
#include "aal/SoundGroup.h"
#include "aal/SoundParam.h"
#include "aal/SoundSource.h"
#include "aal/SoundSourceUnifierSource.h"
#include "aal/SpatialCalculator.h"
#include "aal/SpeakerBalanceUnifier.h"
#include "aal/SpeakerBalanceUnifierMgr.h"
#include "aal/SystemAccessor.h"

namespace aal {

// NON_MATCHING: the compiler zero-initializes the target's own list node because sead::ListNode has
// default member initializers, which the original constructor leaves untouched; the independent
// member stores are also scheduled in a different order. Only that initialisation and instruction
// scheduling differ.
SoundSourceUnifierTarget::SoundSourceUnifierTarget() : mSpeakerBalanceUnifier(nullptr), mHandle() {
    mCondition.mArbiterFrame = 0;
    mCondition.mSoundGroup = nullptr;
    mSourceList.initOffset(offsetof(SoundSourceUnifierSource, mTargetListNode));
}

SoundSourceUnifierTarget::~SoundSourceUnifierTarget() {
    finalize();
}

void SoundSourceUnifierTarget::initialize(const SoundSourceUnifierCondition& condition) {
    mCondition = condition;
    mSpeakerBalanceUnifier =
        SystemAccessor::getSpeakerBalanceUnifierMgr()->allocSpeakerBalanceUnifier(mCondition.mName,
                                                                                  nullptr);
}

void SoundSourceUnifierTarget::finalize() {
    if (mSpeakerBalanceUnifier != nullptr) {
        SystemAccessor::getSpeakerBalanceUnifierMgr()->freeSpeakerBalanceUnifier(
            mSpeakerBalanceUnifier);
        mSpeakerBalanceUnifier = nullptr;
    }

    mSourceList.clear();
    mCondition.mName.clear();
    mCondition.mArbiterFrame = 0;
    mCondition.mSoundGroup = nullptr;
}

// NON_MATCHING: the flag that limits parameter setup to the first source is decremented in the
// original, but the compiler canonicalises it into an incrementing counter; only the flag's
// representation and register allocation differ.
void SoundSourceUnifierTarget::calc() {
    s32 first = 0;
    sead::OffsetList<SoundSourceUnifierSource>::iterator it = mSourceList.begin();
    sead::OffsetList<SoundSourceUnifierSource>::iterator itEnd = mSourceList.end();
    for (; it != itEnd; ++it, --first) {
        SoundSourceUnifierSource& source = *it;
        if (first == 0)
            setParamsFromSoundSource(source.mSoundSource);
        source.updatePosition_();
    }
}

void SoundSourceUnifierTarget::setParamsFromSoundSource(SoundSource* soundSource) {
    SoundSource* playingSource = mHandle.getSoundSource();
    if (playingSource != nullptr) {
        SoundParam::copy(&playingSource->mDefaultParam, soundSource->mDefaultParam);
        SoundParam::copy(&playingSource->mParam, soundSource->mParam);
        playingSource->setPriority(soundSource->mPriority);
    }

    if (mSpeakerBalanceUnifier != nullptr) {
        f32 spread = soundSource->mDefaultParam.getSpread() + soundSource->mParam.getSpread();
        if (soundSource->mEmitter != nullptr)
            spread += soundSource->mEmitter->mDefaultParam.getSpread();
        if (soundSource->mSoundGroup != nullptr)
            spread += soundSource->mSoundGroup->mComputedParam->getSpread();
        mSpeakerBalanceUnifier->setSpread(spread);
    }
}

// NON_MATCHING: the temporary result is placed in a different stack slot, so its address is formed
// off the frame pointer instead of the stack pointer; only stack slot allocation differs.
s32 SoundSourceUnifierTarget::startSound(const AssetInfo& assetInfo,
                                         SoundSource::SetupInfo* setupInfo) {
    if (mSpeakerBalanceUnifier == nullptr)
        return static_cast<s32>(StartResult::NoSpeakerBalanceUnifier);

    StartResult result = StartResult::Success;
    mHandle = mSpeakerBalanceUnifier->emit(assetInfo, setupInfo, &result);
    return static_cast<s32>(result);
}

void SoundSourceUnifierTarget::stopSound(f32 fadeOut) {
    mHandle.stop(fadeOut, 0.0f);
}

void SoundSourceUnifierTarget::addSource(SoundSourceUnifierSource* source) {
    if (source == nullptr || mSpeakerBalanceUnifier == nullptr || source->mUnifiable == nullptr)
        return;

    mSpeakerBalanceUnifier->addUnifiable(source->mUnifiable);
    mSourceList.pushBack(source);
}

void SoundSourceUnifierTarget::removeSource(SoundSourceUnifierSource* source) {
    if (source == nullptr || mSpeakerBalanceUnifier == nullptr)
        return;

    if (source->mUnifiable != nullptr)
        mSpeakerBalanceUnifier->removeUnifiable(source->mUnifiable);
    if (mSourceList.isNodeLinked(source))
        mSourceList.erase(source);
}

bool SoundSourceUnifierTarget::isActive() const {
    return mHandle.isActive();
}

// NON_MATCHING: the loads of the unifier pointer and the interior number are emitted in the
// opposite order; only instruction scheduling differs.
void SoundSourceUnifierTarget::setParamsFromSoundSourceFirst(SoundSource* soundSource) {
    if (mSpeakerBalanceUnifier != nullptr) {
        SpatialCalculator* spatialCalculator = soundSource->mSpatialCalculator;
        if (spatialCalculator != nullptr) {
            mSpeakerBalanceUnifier->setAttenuator(spatialCalculator->mSetting.mAttenuator);
            mSpeakerBalanceUnifier->mAreaActiveFlags = spatialCalculator->mSetting.mAreaActiveFlags;
            mSpeakerBalanceUnifier->setInteriorNum(soundSource->mInteriorNum);
            mSpeakerBalanceUnifier->setListenerDirectivityEnabled(
                spatialCalculator->mSetting.isListenerDirectivityEnabled());
        }
    }

    const f32 fadeInTime = soundSource->getFadeInTimeIfBeforePlaying();
    if (fadeInTime >= 0.0f)
        mHandle.setFadeInTime(fadeInTime);
    mHandle.setFadeCurveType(soundSource->mFadeCurveType);
    setParamsFromSoundSource(soundSource);
}

}  // namespace aal
