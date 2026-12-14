#include "aal/Group.h"

#include <basis/seadNew.h>

#include "aal/GroupDucker.h"
#include "aal/GroupLimiter.h"

namespace aal {

// NON_MATCHING: the compiler emits the zeroing of _168/_170 after the zeroing of the four sound
// counters, while the original emits it before them. The stores are independent and the rest of
// the function is identical.
Group::Group()
    : sead::TTreeNode<Group*>(this), mInitialized(false), mDucker(nullptr), _98(0),
      mComputedParam(nullptr), mParamBuffer(nullptr), mDuckingVolume(1.0f),
      mDuckingVolumeFloor(0.0f), mDuckingMode(DuckingMode::Min), _13c(0), mIsDefaultParamSet(true),
      mLimiter(nullptr), mNumSounds(0) {
    _168 = 0;
    _170 = 0;
    mActiveSoundNum = 0;
    mChannelNum = 0;
    mVirtualizedSoundNum = 0;
    mMutedSoundNum = 0;
}

Group::~Group() {
    if (!mInitialized)
        return;

    if (mDucker) {
        mDucker->finalize();
        delete mDucker;
        mDucker = nullptr;
    }
    if (mParamBuffer) {
        operator delete(mParamBuffer);
        mParamBuffer = nullptr;
    }
    mComputedParam = nullptr;
    if (mLimiter) {
        mLimiter->finalize();
        delete mLimiter;
        mLimiter = nullptr;
    }
    mInitialized = false;
}

void Group::initialize(const sead::SafeStringBase<char>& name, sead::Heap* heap) {
    if (mInitialized)
        return;

    setObjName(name);

    mParamBuffer = new (heap, 0x20) u8[0x40];
    mComputedParam = new (mParamBuffer) SoundParam();

    mDucker = new (heap, 8) GroupDucker(this);
    mLimiter = new (heap, 8) GroupLimiter();
    mLimiter->initialize(this, heap);

    mIsDefaultParamSet = !SoundParam::isInitial(mDefaultParam);
    mInitialized = true;
}

void Group::finalize() {
    if (!mInitialized)
        return;

    if (mDucker) {
        mDucker->finalize();
        delete mDucker;
        mDucker = nullptr;
    }
    if (mParamBuffer) {
        operator delete(mParamBuffer);
        mParamBuffer = nullptr;
    }
    mComputedParam = nullptr;
    if (mLimiter) {
        mLimiter->finalize();
        delete mLimiter;
        mLimiter = nullptr;
    }
    mInitialized = false;
}

s32 Group::calcTreeDepth() const {
    s32 depth = 0;
    for (auto* node = parent(); node; node = node->parent())
        ++depth;
    return depth;
}

s32 Group::calcActiveSoundLimit() {
    return mLimiter->calcActiveSoundLimit();
}

s32 Group::calcRequestSoundLimit() {
    return mLimiter->calcRequestSoundLimit();
}

void Group::calcNumSounds() {
    Group* parent = getParent();
    if (!parent)
        return;

    s32 active = mActiveSoundNum;
    s32 channel = mChannelNum;
    s32 virtualized = mVirtualizedSoundNum;
    s32 muted = mMutedSoundNum;
    parent->mActiveSoundNum += active;
    parent->mChannelNum += channel;
    parent->mVirtualizedSoundNum += virtualized;
    parent->mMutedSoundNum += muted;
}

Group* Group::getParent() const {
    auto* node = parent();
    return node ? node->value() : nullptr;
}

void Group::pushDescendantGroupArray(sead::PtrArray<Group>* array) {
    if (!array)
        return;

    for (auto* node = child(); node; node = node->next())
        node->value()->pushDescendantGroupArrayChild_(array);
}

void Group::pushDescendantGroupArrayChild_(sead::PtrArray<Group>* array) {
    array->pushBack(this);

    for (auto* node = child(); node; node = node->next())
        node->value()->pushDescendantGroupArrayChild_(array);
}

void Group::setDefaultParam(const SoundParam& param) {
    SoundParam::copy(&mDefaultParam, param);
    mIsDefaultParamSet = !SoundParam::isInitial(mDefaultParam);
}

void Group::invalidateORNode() {}

void Group::setDuckingVolumeFloor(f32 floor) {
    if (floor >= 0.0f && floor <= 1.0f)
        mDuckingVolumeFloor = floor;
}

void Group::calcInit_() {
    mLimiter->calc();
    mNumSounds = 0;
    mActiveSoundNum = 0;
    mChannelNum = 0;
    mVirtualizedSoundNum = 0;
    mMutedSoundNum = 0;
}

void Group::calcParam_() {
    mNumSounds = mActiveSoundNum + mVirtualizedSoundNum + mMutedSoundNum;
    if (mNumSounds == 0)
        return;

    if (mIsDefaultParamSet) {
        SoundParam::aggregate(mComputedParam, mDefaultParam, mParam);

        Group* parent = getParent();
        if (parent)
            SoundParam::aggregate(mComputedParam, *parent->mComputedParam);
    } else {
        Group* parent = getParent();
        if (parent)
            SoundParam::aggregate(mComputedParam, *parent->mComputedParam, mParam);
        else
            SoundParam::copy(mComputedParam, mParam);
    }

    calcSilence_();
}

void Group::calcDucker_() {
    if (mDucker)
        mDucker->calc();
}

void Group::aggregateDuckingVolumeFromDucker_(f32 volume) {
    switch (mDuckingMode) {
    case DuckingMode::Multiply:
        mDuckingVolume *= volume;
        break;
    case DuckingMode::Min:
        mDuckingVolume = mDuckingVolume < volume ? mDuckingVolume : volume;
        break;
    }
}

void Group::calcDuckingVolume_() {
    if (mNumSounds == 0)
        return;

    Group* parent = getParent();
    if (parent) {
        switch (mDuckingMode) {
        case DuckingMode::Multiply:
            mDuckingVolume *= parent->mDuckingVolume;
            break;
        case DuckingMode::Min: {
            f32 volume = mDuckingVolume;
            f32 parent_volume = parent->mDuckingVolume;
            mDuckingVolume = volume < parent_volume ? volume : parent_volume;
            break;
        }
        }
    }

    f32 volume = mDuckingVolume;
    f32 floor = mDuckingVolumeFloor;
    mDuckingVolume = volume < floor ? floor : volume;
}

bool Group::isOnDucking() const {
    return mActiveSoundNum > 0;
}

const sead::SafeStringBase<char>& Group::getDuckingSourceName() const {
    return mObjName;
}

void Group::calcSilence_() {}

}  // namespace aal
