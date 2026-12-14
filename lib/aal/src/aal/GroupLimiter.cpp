#include "aal/GroupLimiter.h"

#include "aal/ActiveSoundLimiter.h"
#include "aal/Group.h"
#include "aal/GroupMgr.h"
#include "aal/RequestIntervalLimiter.h"
#include "aal/RequestSoundLimiter.h"
#include "aal/SoundGroup.h"
#include "aal/SoundSource.h"
#include "aal/SystemAccessor.h"

namespace aal {

GroupLimiter::GroupLimiter()
    : mInitialized(false), mGroup(nullptr), mActiveSoundLimiter(nullptr),
      mRequestSoundLimiter(nullptr), mRequestIntervalLimiter(nullptr),
      mActiveSoundLimitList(nullptr), mRequestSoundLimitList(nullptr),
      mUpperActiveSoundLimitList(nullptr), mUpperRequestSoundLimitList(nullptr),
      mUsingRequestIntervalLimiter(nullptr), _58{}, _60(-1), _64(0), _68(-1), _6c(0), _70(0.0f),
      _74(1.0f), _78(1.0f), _7c(false), _80(0) {}

GroupLimiter::~GroupLimiter() {
    finalize();
}

void GroupLimiter::initialize(Group* group, sead::Heap*) {
    if (mInitialized)
        return;

    mGroup = group;
    mInitialized = true;
}

void GroupLimiter::finalize() {
    mInitialized = false;
}

void GroupLimiter::calc() {
    if (mRequestIntervalLimiter)
        mRequestIntervalLimiter->calc();
}

void GroupLimiter::calcActiveSoundLimit() {
    if (!mActiveSoundLimiter || !mActiveSoundLimitList)
        return;

    mActiveSoundLimiter->mVirtualizedBy = 2;
    mActiveSoundLimiter->calcLimit(mActiveSoundLimitList);

    const auto end = mActiveSoundLimitList->robustEnd();
    for (auto it = mActiveSoundLimitList->robustBegin(); it != end; ++it) {
        SoundSource* source = &*it;
        mActiveSoundLimitList->erase(source);

        if (source->mState == SoundSource::State::Stopped)
            continue;

        if (!mUpperActiveSoundLimitList ||
            source->isVirtualized(
                static_cast<SoundSource::VirtualizedBy>(mActiveSoundLimiter->mVirtualizedBy))) {
            if (source->mSoundGroup)
                source->mSoundGroup->addToPlayingSoundSources(source);
        } else {
            mUpperActiveSoundLimitList->pushBack(source);
        }
    }
}

void GroupLimiter::calcRequestSoundLimit() {
    if (mRequestSoundLimiter && mRequestSoundLimitList)
        mRequestSoundLimiter->calcLimit(mRequestSoundLimitList, mUpperRequestSoundLimitList);
}

bool GroupLimiter::limitRequestInterval(SoundSource* source) {
    if (mUsingRequestIntervalLimiter)
        return mUsingRequestIntervalLimiter->limit(source);
    return true;
}

void GroupLimiter::updateUpperActiveSoundLimitList() {
    mUpperActiveSoundLimitList = nullptr;
    for (Group* group = mGroup->getParent(); group; group = group->getParent()) {
        if (group->mLimiter->mActiveSoundLimitList) {
            mUpperActiveSoundLimitList = group->mLimiter->mActiveSoundLimitList;
            break;
        }
    }
}

void GroupLimiter::updateUpperRequestSoundLimitList() {
    mUpperRequestSoundLimitList = nullptr;
    for (Group* group = mGroup->getParent(); group; group = group->getParent()) {
        if (group->mLimiter->mRequestSoundLimitList) {
            mUpperRequestSoundLimitList = group->mLimiter->mRequestSoundLimitList;
            break;
        }
    }
}

void GroupLimiter::updateUsingRequestIntervalLimiter() {
    mUsingRequestIntervalLimiter = nullptr;
    for (Group* group = mGroup; group; group = group->getParent()) {
        if (group->mLimiter->mRequestIntervalLimiter)
            mUsingRequestIntervalLimiter = group->mLimiter->mRequestIntervalLimiter;
    }
}

bool GroupLimiter::addToActiveSoundLimitList(sead::OffsetList<SoundSource>* list) {
    if (!list)
        return false;

    sead::OffsetList<SoundSource>* target = mActiveSoundLimitList;
    if (!target)
        target = mUpperActiveSoundLimitList;
    if (!target)
        return false;

    const auto end = list->robustEnd();
    for (auto it = list->robustBegin(); it != end; ++it) {
        SoundSource* source = &*it;
        list->erase(source);
        target->pushBack(source);
    }

    return true;
}

bool GroupLimiter::addToRequestSoundLimitList(SoundSource* source) {
    if (!source)
        return false;

    sead::OffsetList<SoundSource>* target = mRequestSoundLimitList;
    if (!target)
        target = mUpperRequestSoundLimitList;
    if (!target)
        return false;

    target->pushBack(source);
    return true;
}

void GroupLimiter::setActiveSoundLimiter(ActiveSoundLimiter* limiter,
                                         sead::OffsetList<SoundSource>* list) {
    mActiveSoundLimiter = limiter;
    mActiveSoundLimitList = list;
    SystemAccessor::getGroupMgr()->updateActiveSoundLimiterStructure();
}

void GroupLimiter::setRequestSoundLimiter(RequestSoundLimiter* limiter,
                                          sead::OffsetList<SoundSource>* list) {
    mRequestSoundLimiter = limiter;
    mRequestSoundLimitList = list;
    SystemAccessor::getGroupMgr()->updateRequestSoundLimiterStructure();
}

void GroupLimiter::setRequestIntervalLimiter(RequestIntervalLimiter* limiter) {
    mRequestIntervalLimiter = limiter;
    SystemAccessor::getGroupMgr()->updateRequestIntervalLimiterStructure();
}

}  // namespace aal
