#include "aal/SoundGroup.h"

#include <basis/seadNew.h>
#include <cstddef>

#include "aal/GroupLimiter.h"
#include "aal/SoundSource.h"

namespace aal {

// NON_MATCHING: sead::ListImpl's default constructor value-initializes the sentinel node before
// linking it, so one extra store clearing a sentinel pointer is emitted for mSoundList.
SoundGroup::SoundGroup()
    : mReleaseTime(0.0f), mAllowEmitFlags(0xff), mSilenceFader(nullptr), mSoundList() {
    mSoundList.initOffset(offsetof(SoundSource, mSoundGroupListNode));
}

SoundGroup::~SoundGroup() {
    if (!mInitialized)
        return;

    if (mSilenceFader) {
        delete mSilenceFader;
        mSilenceFader = nullptr;
    }

    Group::finalize();
}

void SoundGroup::initialize(const sead::SafeStringBase<char>& name, sead::Heap* heap) {
    if (mInitialized)
        return;

    mSilenceFader = new (heap, 8) SimpleTimedFader(1.0f);
    if (mSilenceFader)
        mSilenceFader->moveTo(1.0f, 0.0f);

    Group::initialize(name, heap);
}

void SoundGroup::finalize() {
    if (!mInitialized)
        return;

    if (mSilenceFader) {
        delete mSilenceFader;
        mSilenceFader = nullptr;
    }

    Group::finalize();
}

void SoundGroup::stopAllSound(f32 fade_time) {
    for (SoundSource& source : mSoundList)
        source.stop(fade_time, 0.0f);

    for (Group* group = this; group; group = group->getParent()) {
        sead::OffsetList<SoundSource>* list = group->mLimiter->mRequestSoundLimitList;
        if (!list)
            continue;

        mCriticalSection.lock();
        const auto end = list->robustEnd();
        for (auto it = list->robustBegin(); it != end; ++it) {
            SoundSource* source = &*it;
            if (source->mSoundGroup != this)
                continue;

            list->erase(source);
            source->stop(fade_time, 0.0f);
        }
        mCriticalSection.unlock();
    }
}

void SoundGroup::pauseAllSound(bool paused, f32 fade_time) {
    for (SoundSource& source : mSoundList)
        source.pause(paused, fade_time);

    for (Group* group = this; group; group = group->getParent()) {
        sead::OffsetList<SoundSource>* list = group->mLimiter->mRequestSoundLimitList;
        if (!list)
            continue;

        const auto end = list->robustEnd();
        for (auto it = list->robustBegin(); it != end; ++it) {
            SoundSource* source = &*it;
            if (source->mSoundGroup == this)
                source->pause(paused, fade_time);
        }
    }
}

void SoundGroup::pauseAllSound(sead::BitFlag<u8> flags, bool paused, f32 fade_time) {
    for (SoundSource& source : mSoundList)
        source.pause(flags, paused, fade_time);

    for (Group* group = this; group; group = group->getParent()) {
        sead::OffsetList<SoundSource>* list = group->mLimiter->mRequestSoundLimitList;
        if (!list)
            continue;

        const auto end = list->robustEnd();
        for (auto it = list->robustBegin(); it != end; ++it) {
            SoundSource* source = &*it;
            if (source->mSoundGroup == this)
                source->pause(flags, paused, fade_time);
        }
    }
}

void SoundGroup::allowEmit(bool enabled) {
    mAllowEmitFlags.change(0xff, enabled);
}

void SoundGroup::allowEmit(sead::BitFlag<u8> flags, bool enabled) {
    mAllowEmitFlags.change(flags, enabled);
}

void SoundGroup::silence(bool silenced, f32 fade_time) {
    if (fade_time >= 0.0f) {
        if (mSilenceFader) {
            if (silenced)
                mSilenceFader->moveTo(0.0f, fade_time);
            else
                mSilenceFader->moveTo(1.0f, fade_time);
        }
    }
}

void SoundGroup::setReleaseTime(f32 time) {
    if (time >= 0.0f)
        mReleaseTime = time;
}

bool SoundGroup::addSound(SoundSource* source) {
    if (!source)
        return false;

    if (!source->mSpatialSetting.isUnified() && source->mState <= SoundSource::State::Playing &&
        !source->isLooped()) {
        if (!mLimiter->limitRequestInterval(source))
            return false;

        mCriticalSection.lock();
        bool added = mLimiter->addToRequestSoundLimitList(source);
        mCriticalSection.unlock();

        if (added)
            return true;
    }

    mCriticalSection.lock();
    mSoundList.pushBack(source);
    mCriticalSection.unlock();
    return true;
}

void SoundGroup::addToPlayingSoundSources(SoundSource* source) {
    if (!source)
        return;

    mSoundList.pushBack(source);
}

void SoundGroup::removeSound(SoundSource* source) {
    if (source) {
        if (mSoundList.indexOf(source) >= 0)
            mSoundList.erase(source);
    }

    for (Group* group = this; group; group = group->getParent()) {
        sead::OffsetList<SoundSource>* list = group->mLimiter->mRequestSoundLimitList;
        if (!list)
            continue;

        const auto end = list->robustEnd();
        for (auto it = list->robustBegin(); it != end; ++it) {
            if (&*it == source)
                list->erase(source);
        }
    }
}

s32 SoundGroup::getStartWaitSoundNum() const {
    s32 count = 0;
    for (const Group* group = this; group; group = group->getParent()) {
        sead::OffsetList<SoundSource>* list = group->mLimiter->mRequestSoundLimitList;
        if (!list)
            continue;

        for (SoundSource& source : *list) {
            if (source.mSoundGroup == this)
                ++count;
        }
    }
    return count;
}

void SoundGroup::calcSilence_() {
    if (!mSilenceFader)
        return;

    mSilenceFader->calc();
    mComputedParam->setVolume(mComputedParam->getVolume() * mSilenceFader->getValue());
}

void SoundGroup::calcActiveSoundLimit() {
    mLimiter->addToActiveSoundLimitList(&mSoundList);
    mLimiter->calcActiveSoundLimit();
}

void SoundGroup::calcNumSounds() {
    for (SoundSource& source : mSoundList) {
        if (source.mSpatialSetting.isUnified()) {
            ++mMutedSoundNum;
        } else if (source.isVirtualized()) {
            ++mVirtualizedSoundNum;
        } else {
            ++mActiveSoundNum;
            for (s32 i = 0; i < source.mNumChannels; ++i)
                mChannelNum += source.getChannelNum(i);
        }
    }

    Group::calcNumSounds();
}

}  // namespace aal
