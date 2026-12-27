#include "KingSystem/Sound/sndSLinkSoundEmitter.h"

#include <prim/seadScopedLock.h>
#include "KingSystem/Sound/sndSoundXLinkUserEntry.h"
#include "KingSystem/Sound/sndSoundXLinkUserPool.h"
#include "xlink2/xlink2Event.h"
#include "xlink2/xlink2Util.h"

namespace ksys::snd {

SLinkSoundEmitter::SLinkSoundEmitter()
    : mInitialized(false), mPendingUserName(sead::SafeString::cEmptyString), mEmitPending(false),
      mAssetKey(sead::SafeString::cEmptyString), mPool(nullptr), mEntry(nullptr) {}

SLinkSoundEmitter::~SLinkSoundEmitter() {
    finalize();
}

void SLinkSoundEmitter::init(SoundXLinkUserPool* pool, const sead::SafeString& asset_key) {
    if (mInitialized)
        return;
    mPool = pool;
    mAssetKey = asset_key;
    mInitialized = true;
}

void SLinkSoundEmitter::finalize() {
    if (!mInitialized)
        return;
    releaseUser();
    mPool = nullptr;
    mInitialized = false;
}

void SLinkSoundEmitter::releaseUser() {
    if (!mPool || !mEntry)
        return;

    auto* entry = mEntry;
    {
        sead::ScopedLock<sead::CriticalSection> lock(&entry->mCriticalSection);
        if (--entry->mRefCount == 0) {
            entry->releaseResources();
            if (entry->mUserInstance)
                entry->mUserInstance->sleep();
        }
    }
    mEntry = nullptr;
}

inline bool SLinkSoundEmitter::hasActiveEvent() {
    const auto* event = mHandle.getEvent();
    return event && event->getCreateId() == u32(mHandle.getCreateId());
}

inline void SLinkSoundEmitter::emit() {
    if (!mEntry || mAssetKey.isEmpty())
        return;
    if (auto* user = mEntry->mUserInstance) {
        onPreEmit(user);
        mHandle = user->searchAndEmit(mAssetKey.cstr());
        onPostEmit(user, &mHandle);
    }
}

void SLinkSoundEmitter::calc() {
    if (!mPendingUserName.isEmpty() && !hasActiveEvent()) {
        releaseUser();
        if (mPool && !mEntry) {
            mEntry = mPool->acquireUser(mPendingUserName);
            if (mEntry)
                mEmitPending = true;
        }
        mPendingUserName.clear();
    }

    if (mEmitPending && isReady()) {
        emit();
        mEmitPending = false;
    }
}

bool SLinkSoundEmitter::isReady() const {
    return mEntry && mEntry->isReady();
}

inline void SLinkSoundEmitter::fadeAndCancel(bool loops_only, s32 fade_time) {
    if (hasActiveEvent()) {
        const char* format =
            loops_only ? "HandleSLink::fadeIfLoopSound(%s)" : "HandleSLink::fade(%s)";
        auto* user = mHandle.getEvent()->getUserInstance();
        user->checkAndErrorCallInCalc(
            format, xlink2::solveOffset<char>(mHandle.getEvent()->getAssetCallTable()->keyNamePos));
        user->printLogFadeOrKill(
            mHandle.getEvent(), format,
            xlink2::solveOffset<char>(mHandle.getEvent()->getAssetCallTable()->keyNamePos));
        if (loops_only)
            mHandle.getEvent()->fadeBySystem();
        else
            mHandle.getEvent()->fade(fade_time);
    }
    mPendingUserName.clear();
    mEmitPending = false;
}

void SLinkSoundEmitter::play(const sead::SafeString& user_name) {
    fadeAndCancel(true, 0);
    if (mEntry && user_name == mEntry->getUserName()) {
        if (mEntry->isReady())
            emit();
        else
            mEmitPending = true;
    } else {
        mPendingUserName.copy(user_name);
    }
}

void SLinkSoundEmitter::replay() {
    if (!isReady())
        return;
    fadeAndCancel(true, 0);
    emit();
}

void SLinkSoundEmitter::stop(s32 fade_time) {
    fadeAndCancel(false, fade_time);
}

bool SLinkSoundEmitter::isPlaying() {
    return hasActiveEvent() || !mPendingUserName.isEmpty() || mEmitPending;
}

bool SLinkSoundEmitter::isFree() const {
    return !mEntry && mPendingUserName.isEmpty();
}

const char* SLinkSoundEmitter::getUserName() const {
    if (!mPendingUserName.isEmpty())
        return mPendingUserName.cstr();
    return mEntry ? mEntry->getUserName() : nullptr;
}

xlink2::UserInstanceSLink* SLinkSoundEmitter::getUserInstance() const {
    return mEntry ? mEntry->mUserInstance : nullptr;
}

}  // namespace ksys::snd
