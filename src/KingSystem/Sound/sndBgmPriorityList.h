#pragma once

#include <container/seadOffsetList.h>
#include <container/seadSafeArray.h>
#include <prim/seadSafeString.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::snd {

class BgmFadeSLinkUser;
class MusicTransitionSetting;

/// Keeps the BGMs ordered by priority.
class BgmPriorityList {
public:
    BgmPriorityList();
    virtual ~BgmPriorityList();

    void calc();
    void add(BgmFadeSLinkUser* user);
    void remove(BgmFadeSLinkUser* user);

    /// Counts users with live instances, not all users with a pending or active request.
    s32 getNumPlayingUsers() const { return mNumPlayingUsers; }

private:
    void sortUsers();

    static bool sUseMinimumPriority;
    static s32 sMinimumPriority;
    static f32 sPlayLimitFadeTime;
    static bool sWithinPlayLimit;

    MusicTransitionSetting* mTransitionSetting = nullptr;
    sead::OffsetList<BgmFadeSLinkUser> mUsers;
    bool mNeedsSort = false;
    sead::CriticalSection mCriticalSection;
    u32 mFrame = 0;
    sead::FixedSafeString<32> mLastWinningCategory;
    s32 mNumActiveUsers = 0;
    s32 mNumPlayingUsers = 0;
    /// Only the first two users with live instances are remembered for the next update.
    sead::SafeArray<BgmFadeSLinkUser*, 2> mPlayingUsers;
    bool mPlayLimitReached = false;
};
KSYS_CHECK_SIZE_NX150(BgmPriorityList, 0xd0);

BgmPriorityList* getBgmPriorityList();

}  // namespace ksys::snd
