#include "KingSystem/Sound/sndBgmMgr.h"

#include <aal/AssetInfo.h>
#include <aal/Settings.h>
#include <aal/SpeakerChannel.h>
#include <aal/SpeakerChannelVolume.h>
#include <aal/SystemAccessor.h>
#include <basis/seadNew.h>

#include "KingSystem/Sound/sndBgmEntryList.h"
#include "KingSystem/Sound/sndBgmGroup.h"
#include "KingSystem/Sound/sndBgmPriorityList.h"
#include "KingSystem/Sound/sndBgmSLinkMgr.h"
#include "KingSystem/Sound/sndMusicDefinition.h"
#include "KingSystem/Sound/sndMusicInfoMgr.h"
#include "KingSystem/Sound/sndSound.h"

namespace ksys::snd {

BgmMgr::BgmMgr() : mFader(0.0f) {
    mFreeList.setWork(mNodePool, 0x18, 16);
    mMaxNum = 16;
    mBgmSLinkMgr = nullptr;
    mFlags2 = 0;
}

BgmMgr::~BgmMgr() {
    if (mBgmPriorityList) {
        delete mBgmPriorityList;
        mBgmPriorityList = nullptr;
    }
    if (mMusicInfoMgr) {
        delete mMusicInfoMgr;
        mMusicInfoMgr = nullptr;
    }
    if (mBgmSLinkMgr) {
        delete mBgmSLinkMgr;
        mBgmSLinkMgr = nullptr;
    }
    if (mBgmEntryList) {
        delete mBgmEntryList;
        mBgmEntryList = nullptr;
    }
    if (mWorkHeap) {
        mWorkHeap->destroy();
        mWorkHeap = nullptr;
    }
    mInstances.freeBuffer();
    mHandles.freeBuffer();
}

void BgmMgr::init(sead::Heap* heap, sead::Heap* heap2) {
    mWorkHeap = sead::ExpHeap::create(0x400, "BgmMgrWork", heap, 8,
                                      sead::Heap::cHeapDirection_Forward, true);
    mInstances.tryAllocBuffer(16, heap, 8);
    mHandles.tryAllocBuffer(16, heap, 8);
    registerBmscdefEntryFactory(heap);
    mBgmEntryList = new (heap, 8) BgmEntryList();
    mBgmEntryList->init(heap);
}

inline f32 BgmMgr::getFadeOutTime(BgmFadeType fade_type) const {
    switch (fade_type.value()) {
    case BgmFadeType::Normal:
        return mFadeOutTime;
    case BgmFadeType::Short:
        return mFadeOutTimeShort;
    default:
        return 0.1f;
    }
}

inline void BgmMgr::restartFader(f32 fade_sec) {
    mFader.setValueImmediate(0.0f);
    mFader.moveTo(1.0f, fade_sec);
}

void BgmMgr::stopAll() {
    stop(BgmFadeType::Normal);
    if (mBgmEntryList)
        mBgmEntryList->stopAll(mFadeOutTime);
    mFlags.reset(EntryStartPending);
}

void BgmMgr::stop(BgmFadeType fade_type) {
    if (mBgmGroup && mFlags.isOn(GroupStarted)) {
        const f32 fade_sec = getFadeOutTime(fade_type);
        mBgmGroup->stop(fade_sec);
        restartFader(fade_sec);
        mFlags.reset(GroupStarted);
    }
    mFlags.reset(GroupStartPending);
}

void BgmMgr::clear() {
    if (mBgmGroup) {
        delete mBgmGroup;
        mBgmGroup = nullptr;
    }
    if (mBgmEntryList)
        mBgmEntryList->clear();
    mBgmGroupType = 0;
}

s32 BgmMgr::getNumPlayingUsers() const {
    return mBgmPriorityList->getNumPlayingUsers();
}

void BgmMgr::start(BgmFadeType fade_type) {
    if (mBgmGroup && mFlags.isOff(GroupStarted)) {
        const f32 fade_sec = fade_type == BgmFadeType::Normal ? mFadeInTime : 0.0f;
        mBgmGroup->start(fade_sec);
        restartFader(fade_sec);
        mFlags.set(GroupStarted);
    }
}

void BgmMgr::startPending() {
    if (mFlags.isOn(GroupStartPending)) {
        start(BgmFadeType::NoFade);
        mFlags.reset(GroupStartPending);
    }
    if (mFlags.isOn(EntryStartPending)) {
        startEntries(BgmFadeType::NoFade);
        mFlags.reset(EntryStartPending);
    }
}

void BgmMgr::startEntries(BgmFadeType fade_type) {
    if (mBgmEntryList)
        mBgmEntryList->startObserved(fade_type == BgmFadeType::Normal ? mFadeInTime : 0.0f);
}

BgmMgr::BgmInstance* BgmMgr::getFreeInstance() {
    for (s32 i = 0; i < mInstances.size(); ++i) {
        auto* instance = mInstances.get(i);
        if (!instance->isLinked()) {
            instance->reset();
            return instance;
        }
    }
    return nullptr;
}

BgmMgr::BgmHandle* BgmMgr::getFreeHandle() {
    for (s32 i = 0; i < mHandles.size(); ++i) {
        auto* handle = mHandles.get(i);
        if (!handle->isActive())
            return handle;
    }
    return nullptr;
}

void BgmMgr::stopEntries(BgmFadeType fade_type) {
    if (mBgmEntryList)
        mBgmEntryList->stopObserved(getFadeOutTime(fade_type));
    mFlags.reset(EntryStartPending);
}

void BgmMgr::BgmHandle::bind(const aal::Handle& handle) {
    mHandle = handle;
    mChannelNum = handle.getAssetInfo()->mReader.getChannelNum();
}

// NON_MATCHING: getBgmMgr is inlined, and the temporary for the sole output device is elided.
// The compiler also shares the right-channel stores with the multi-channel path.
void BgmMgr::BgmHandle::calcSpeakerBalance(aal::SpeakerChannelVolume* out, aal::DeviceType device,
                                           s32 channel_index, s32 speaker_index, f32 volume) {
    using Channel = aal::SpeakerChannel;
    auto* mgr = getBgmMgr();
    if (mgr->isSurroundEnabled() &&
        aal::SystemAccessor::getSettings()->mOutputMode == aal::OutputMode::Surround) {
        const f32 front = mgr->getSurroundFrontVolume();
        const f32 rear =
            mgr->getSurroundRearVolume() * SoundMgr::instance()->getSurroundRearVolumeScale();
        if (mChannelNum == 1) {
            const f32 left = sead::Mathf::sqrt((1.0f - mPan) * 0.5f) * volume;
            out->mVolume[Channel::FrontLeft] = front * left;
            out->mVolume[Channel::RearLeft] = rear * left;
            const f32 right = sead::Mathf::sqrt((1.0f + mPan) * 0.5f) * volume;
            out->mVolume[Channel::FrontRight] = front * right;
            out->mVolume[Channel::RearRight] = rear * right;
        } else if (speaker_index == 0) {
            out->mVolume[Channel::FrontLeft] = front * volume;
            out->mVolume[Channel::RearLeft] = rear * volume;
        } else {
            out->mVolume[Channel::FrontRight] = front * volume;
            out->mVolume[Channel::RearRight] = rear * volume;
        }
    } else if (mChannelNum == 1) {
        const f32 left = sead::Mathf::sqrt((1.0f - mPan) * 0.5f);
        const f32 right = sead::Mathf::sqrt((1.0f + mPan) * 0.5f);
        out->mVolume[Channel::FrontLeft] = left * volume;
        out->mVolume[Channel::FrontRight] = right * volume;
    } else if (speaker_index == 0) {
        out->mVolume[Channel::FrontLeft] = volume;
    } else {
        out->mVolume[Channel::FrontRight] = volume;
    }
}

BgmMgr* getBgmMgr() {
    auto* sound = SoundMgr::instance();
    if (sound && sound->mBgmMgr)
        return sound->mBgmMgr;
    return nullptr;
}

BgmPriorityList* getBgmPriorityList() {
    return SoundMgr::instance()->mBgmMgr->mBgmPriorityList;
}

}  // namespace ksys::snd
