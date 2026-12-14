#include "aal/GroupDucker.h"

#include <basis/seadNew.h>

#include "aal/Group.h"
#include "aal/GroupMgr.h"
#include "aal/Settings.h"
#include "aal/SystemAccessor.h"

namespace aal {

GroupDucker::Target::Target()
    : mGroup(nullptr), mSettings{1.0f, 0.0f, 0.0f, FadeCurveType::Linear},
      mFader(1.0f, FadeCurveType::Linear, 1.0f) {}

bool GroupDucker::Target::isFaderMoving() const {
    return mFader.getValue() != mFader.getTargetValue();
}

f32 GroupDucker::Target::getFaderVolume() const {
    return mFader.getValue();
}

GroupDucker::GroupDucker(IDuckingSource* source)
    : mInitialized(false), mSettings{}, mState(State::Idle), mSource(source), mStateTime(0.0f),
      mDuckingTime(0.0f) {
    mTargets.initOffset(offsetof(Target, mListNode));
    // The source name is evaluated here; release builds do not store the result.
    if (mSource)
        mSource->getDuckingSourceName();
}

GroupDucker::~GroupDucker() {
    finalize();
}

void GroupDucker::initialize(sead::Heap*) {
    if (mInitialized)
        return;

    mStateTime = 0.0f;
    mDuckingTime = 0.0f;
    mState = State::Idle;
    mInitialized = true;
}

void GroupDucker::finalize() {
    mInitialized = false;
}

void GroupDucker::setup(const Settings& settings) {
    mSettings = settings;
}

void GroupDucker::calc() {
    if (mTargets.isEmpty())
        return;

    updateStartEnd_();
    updateState_();

    if (mState == State::Idle) {
        mStateTime = 0.0f;
        mDuckingTime = 0.0f;
        return;
    }

    for (Target& target : mTargets) {
        target.mFader.calc();
        if (target.mGroup)
            target.mGroup->aggregateDuckingVolumeFromDucker_(target.mFader.getValue());
    }

    aal::Settings* settings = SystemAccessor::getSettings();
    if (settings) {
        mStateTime += settings->getFrameDelta();
        mDuckingTime += settings->getFrameDelta();
    }
}

void GroupDucker::updateStartEnd_() {
    switch (mState) {
    case State::Idle:
    case State::UnduckDelay:
    case State::Unducking:
        if (!mSource || !mSource->isOnDucking())
            return;

        if (mSettings.mDuckDelay == 0.0f) {
            for (Target& target : mTargets) {
                target.mFader.setCurveType(target.mSettings.mCurveType);
                target.mFader.moveTo(target.mSettings.mDuckVolume, target.mSettings.mDuckFadeTime);
            }
            mState = State::Ducking;
        } else {
            mState = State::DuckDelay;
        }
        mStateTime = 0.0f;
        return;

    case State::DuckDelay:
    case State::Ducking:
        if (!mSource || !mSource->isOnDucking()) {
            if (mSettings.mRestoreDelay == 0.0f) {
                for (Target& target : mTargets) {
                    target.mFader.setCurveType(target.mSettings.mCurveType);
                    target.mFader.moveTo(1.0f, target.mSettings.mRestoreFadeTime);
                }
                mState = State::Unducking;
            } else {
                mState = State::UnduckDelay;
            }
            mStateTime = 0.0f;
            return;
        }

        if (!(mSettings.mDuckDuration > 0.0f))
            return;
        if (!(mDuckingTime >= mSettings.mDuckDuration))
            return;

        for (Target& target : mTargets) {
            target.mFader.setCurveType(target.mSettings.mCurveType);
            target.mFader.moveTo(1.0f, target.mSettings.mRestoreFadeTime);
        }
        mState = State::DuckFinished;
        return;

    default:
        return;
    }
}

void GroupDucker::updateState_() {
    switch (mState) {
    case State::DuckDelay:
        if (!(mStateTime >= mSettings.mDuckDelay))
            return;

        for (Target& target : mTargets) {
            target.mFader.setCurveType(target.mSettings.mCurveType);
            target.mFader.moveTo(target.mSettings.mDuckVolume, target.mSettings.mDuckFadeTime);
        }
        mState = State::Ducking;
        return;

    case State::Ducking:
        return;

    case State::UnduckDelay:
        if (!(mStateTime >= mSettings.mRestoreDelay))
            return;

        for (Target& target : mTargets) {
            target.mFader.setCurveType(target.mSettings.mCurveType);
            target.mFader.moveTo(1.0f, target.mSettings.mRestoreFadeTime);
        }
        mState = State::Unducking;
        return;

    case State::Unducking:
        for (Target& target : mTargets) {
            if (target.isFaderMoving())
                return;
        }
        mState = State::Idle;
        return;

    case State::DuckFinished:
        for (Target& target : mTargets) {
            if (target.isFaderMoving())
                return;
        }
        if (mSource && mSource->isOnDucking())
            return;
        mState = State::Idle;
        return;

    case State::Suspended:
        for (Target& target : mTargets) {
            target.mFader.setValueImmediate(1.0f);
            if (target.mGroup)
                target.mGroup->aggregateDuckingVolumeFromDucker_(target.mFader.getValue());
        }
        mState = State::Idle;
        return;

    default:
        return;
    }
}

void GroupDucker::suspend() {
    mState = State::Suspended;
}

void GroupDucker::resetState() {
    mState = State::Idle;
}

// NON_MATCHING: the two fields of the embedded list node are zeroed with two separate stores
// instead of one wide store, so one more register is kept live; the values written are identical.
bool GroupDucker::createAndAddTarget(Group* group, const TargetSettings& settings,
                                     sead::Heap* heap) {
    if (!group)
        return false;

    for (Target& target : mTargets) {
        if (target.mGroup == group)
            return false;
    }

    // The original compares the raw pointers, without applying the IDuckingSource base offset.
    if (static_cast<void*>(mSource) == static_cast<void*>(group))
        return false;

    Target* target = new (heap, 8) Target();
    if (!target)
        return false;

    target->mGroup = group;
    target->mSettings = settings;
    target->mFader.setCurveType(target->mSettings.mCurveType);
    target->mFader.setValueImmediate(1.0f);

    if (!target->mListNode.isLinked())
        mTargets.pushBack(target);

    return true;
}

bool GroupDucker::createAndAddTarget(const sead::SafeStringBase<char>& name,
                                     const TargetSettings& settings, sead::Heap* heap) {
    GroupMgr* group_mgr = SystemAccessor::getGroupMgr();
    if (!group_mgr)
        return false;

    Group* group = group_mgr->findGroup(name);
    if (!group)
        return false;

    return createAndAddTarget(group, settings, heap);
}

void GroupDucker::removeAndDestroyAllTargets() {
    if (mTargets.isEmpty())
        return;

    for (Target& target : mTargets.robustRange()) {
        if (mTargets.indexOf(&target) >= 0)
            mTargets.erase(&target);
        delete &target;
    }
}

}  // namespace aal
