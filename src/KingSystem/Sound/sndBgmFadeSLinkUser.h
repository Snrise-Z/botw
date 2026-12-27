#pragma once

#include "KingSystem/Sound/sndBgmSLinkUser.h"

namespace ksys::snd {

struct MusicTransitionLossParam;
struct MusicTransitionWinParam;

/// SLink player whose category participates in priority arbitration.
class BgmFadeSLinkUser : public BgmSLinkUser {
    SEAD_RTTI_OVERRIDE(BgmFadeSLinkUser, BgmSLinkUser)

public:
    explicit BgmFadeSLinkUser(LoadMode mode);
    ~BgmFadeSLinkUser() override;

    void init(sead::Heap* heap, const sead::SafeString& name,
              const sead::PtrArray<xlink2::PropertyDefinition>* properties) override;
    void calc() override;
    f32 getVolume() const override;

    void requestStart();
    void stop(f32 fade_sec);
    void forceStop(f32 fade_sec);
    void resetState();
    s32 getPriority() const;

protected:
    virtual void onPlayStart();
    virtual void calcPlaying();

private:
    friend class BgmPriorityList;

    enum class State {
        Idle,
        StartRequested,
        WaitingToStart,
        Playing,
        FadingOut,
        WaitingToResume,
    };

    /// Lower priorities receive this frame's winning category. Contenders receive the previous
    /// winner, even if the limit on simultaneous players prevents them from winning.
    void updatePriorityState(bool won, const sead::SafeString& other_category);
    void updateWaiting(bool won, const sead::SafeString& other_category);
    void updatePlaying(bool won, const sead::SafeString& other_category);
    void updateFadingOut(bool won);

    sead::FixedSafeString<32> mCategory;
    s32 mCategoryPriority;
    State mState;
    const MusicTransitionLossParam* mLossParam;
    const MusicTransitionWinParam* mWinParam;
    aal::TimedFader mPriorityFader;
    f32 mWaitTime;
    f32 mPlayingTime;
    sead::ListNode mPriorityNode;
    bool mForceTopPriority;
    bool mAllowStateChange;
    bool mForcedStop;
    f32 mLastWinTime;
};
KSYS_CHECK_SIZE_NX150(BgmFadeSLinkUser, 0x180);

void removeBgmFromPriorityList(BgmFadeSLinkUser* user);

}  // namespace ksys::snd
