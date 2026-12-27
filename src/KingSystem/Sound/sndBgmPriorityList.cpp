#include "KingSystem/Sound/sndBgmPriorityList.h"

#include <algorithm>
#include <cstddef>
#include <prim/seadScopedLock.h>
#include "KingSystem/Sound/sndBgmFadeSLinkUser.h"
#include "KingSystem/Sound/sndMusicTransitionSetting.h"

namespace ksys::snd {

static sead::FixedSafeString<32> sForceTopPriorityCategory;
bool BgmPriorityList::sUseMinimumPriority = false;
s32 BgmPriorityList::sMinimumPriority = 0;
f32 BgmPriorityList::sPlayLimitFadeTime = 0.5f;
bool BgmPriorityList::sWithinPlayLimit = true;

BgmPriorityList::BgmPriorityList() {
    mUsers.initOffset(offsetof(BgmFadeSLinkUser, mPriorityNode));
    mPlayingUsers.fill(nullptr);
}

BgmPriorityList::~BgmPriorityList() {
    if (mTransitionSetting) {
        delete mTransitionSetting;
        mTransitionSetting = nullptr;
    }
}

void BgmPriorityList::sortUsers() {
    if (mUsers.size() < 2)
        return;

    // Walk back only over users with lower priority, preserving the order of ties.
    auto it = mUsers.robustBegin(mUsers.nth(1));
    for (auto end = mUsers.robustEnd(); it != end; ++it) {
        auto* user = &*it;
        auto* prev = mUsers.prev(user);
        if (user->getPriority() <= prev->getPriority())
            continue;

        do {
            prev = mUsers.prev(prev);
        } while (prev && user->getPriority() > prev->getPriority());

        if (prev) {
            mUsers.moveAfter(prev, user);
        } else {
            mUsers.erase(user);
            mUsers.pushFront(user);
        }
    }
}

// NON_MATCHING: The stable insertion sort stays out of line and uses the public list operations.
// The compiler combines the force-stop guards and the two stores that clear the player cache.
void BgmPriorityList::calc() {
    auto lock = sead::makeScopedLock(mCriticalSection);
    if (mNeedsSort) {
        sortUsers();
        mNeedsSort = false;
    }

    s32 winning_priority = sUseMinimumPriority ? sMinimumPriority : 0;
    sead::FixedSafeString<32> winning_category;
    s32 num_active = 0;
    u32 num_playing = 0;
    decltype(mPlayingUsers) playing_users{};
    const u32 play_limit = playing_users.size();
    bool limit_reached = false;
    BgmFadeSLinkUser* user_to_stop = nullptr;

    for (auto& user : mUsers) {
        if (user.mState != BgmFadeSLinkUser::State::Idle) {
            const s32 priority = user.getPriority();
            if (priority < winning_priority) {
                user.updatePriorityState(false, winning_category);
            } else {
                // Once a new contender hits the limit, block further starts this frame.
                if ((u32(mNumPlayingUsers) >= play_limit || num_playing >= play_limit) &&
                    mPlayingUsers[0] != &user && mPlayingUsers[1] != &user) {
                    limit_reached = true;
                }
                user.updatePriorityState(!limit_reached, mLastWinningCategory);
                winning_priority = priority;
                if (winning_category.isEmpty())
                    winning_category.append(user.mCategory);
            }
        }

        user.calc();
        if (user.mState != BgmFadeSLinkUser::State::Idle)
            ++num_active;
        if (user.getNumInstances() > 0) {
            if (num_playing < play_limit)
                playing_users[num_playing] = &user;
            ++num_playing;
            if (limit_reached)
                user_to_stop = &user;
        }
    }

    if (limit_reached && user_to_stop && !mPlayLimitReached)
        user_to_stop->forceStop(sPlayLimitFadeTime);
    mPlayLimitReached = limit_reached;
    mLastWinningCategory.clear();
    mLastWinningCategory.append(winning_category);
    mNumActiveUsers = num_active;
    mNumPlayingUsers = s32(num_playing);
    if (num_playing <= play_limit)
        sWithinPlayLimit = true;
    else if (sWithinPlayLimit)
        sWithinPlayLimit = false;

    mPlayingUsers.fill(nullptr);
    const s32 num_cached = std::min(mNumPlayingUsers, mPlayingUsers.size());
    for (s32 i = 0; i < num_cached; ++i)
        mPlayingUsers[i] = playing_users[i];
    ++mFrame;
}

void BgmPriorityList::add(BgmFadeSLinkUser* user) {
    auto lock = sead::makeScopedLock(mCriticalSection);
    if (user->mPriorityNode.isLinked())
        return;

    user->mForceTopPriority = sForceTopPriorityCategory == user->mCategory;
    mUsers.pushFront(user);
    mNeedsSort = true;
}

void BgmPriorityList::remove(BgmFadeSLinkUser* user) {
    auto lock = sead::makeScopedLock(mCriticalSection);
    if (user->mPriorityNode.isLinked())
        mUsers.erase(user);
}

}  // namespace ksys::snd
