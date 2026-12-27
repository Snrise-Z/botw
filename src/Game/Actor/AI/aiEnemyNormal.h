#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace ksys::act {
class AwarenessFilter;
class AwarenessInstance;
class AwarenessSource;
}  // namespace ksys::act

namespace uking::ai {

struct TargetInfo;

class EnemyNormal : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(EnemyNormal, ksys::act::ai::Ai)
public:
    explicit EnemyNormal(const InitArg& arg);
    ~EnemyNormal() override;

    /// Describes the state the enemy should switch to when its current child action ends.
    struct NextState {
        /* 0x00 */ s32 state;
        /* 0x04 */ u32 flags;
        /* 0x08 */ u16 noticeFlags;
    };

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    bool handleMessage_(const ksys::Message& message) override;
    void calc_() override;

    // The virtuals below are declared in the same order as the original vtable. Some of them are
    // still undecompiled; declaring them anyway keeps the notice virtuals at their original slots.
    virtual void changeToInitialState();
    virtual void resetTargetAndChangeToWait();
    virtual void changeToWaitOrGiveUpByHomeDist();
    virtual void changeToWait();
    virtual void changeToGiveUp();
    virtual void changeToLost();
    virtual void changeToAnger();
    virtual void resetAwarenessRange();
    virtual void enlargeAwarenessRange();
    virtual void updateNoticedSoundSource();
    virtual bool isValidSoundPos(const sead::Vector3f& pos);
    virtual bool isOutsideTerritory(const sead::Vector3f& pos, ksys::act::BaseProcLink& link,
                                    bool x);
    virtual bool isInTerritory(const sead::Vector3f& pos, ksys::act::BaseProcLink& link);
    virtual ksys::act::AwarenessSource*
    findAwarenessEntryInTerritory(ksys::act::AwarenessInstance* awareness,
                                  ksys::act::AwarenessFilter* filter);
    virtual void getTerritoryCenterPos(sead::Vector3f* pos);
    virtual void getNoticeResponse(NextState& out, s32 notice_type);
    virtual void getNoticeResponseOnChildEnd(NextState& out, s32 notice_type);
    virtual bool isInNoticeState();
    virtual s32 getNoticeType(s32 index);
    virtual s32 getNumNoticeTypes();
    virtual bool isWaiting();
    virtual bool isGivingUpOrLost();
    virtual bool findNoticeTarget(TargetInfo* target, NextState& next);
    virtual void setNoticeTarget(s32 notice_type, TargetInfo* target);
    virtual void onNoticeTargetSet(s32 notice_type, TargetInfo* target);
    virtual void updateChildTarget();
    virtual void getNextStateOnChildEnd(NextState& out);
    virtual void getNextStateOnChildChangeable(NextState& out);
    virtual void applyNextStateFlags(NextState& out);
    virtual bool overrideNextState(NextState& out);
    virtual void resetTarget();
    virtual void allocTargetInfoMaybe();
    virtual bool findNoticeableSound(TargetInfo* target, NextState& next);
    virtual bool findNoticeTargetCandidate(TargetInfo* target, NextState& next);
    virtual bool findTerrorSource(TargetInfo* target, NextState& next);
    virtual bool changeToAttackReaction(TargetInfo* target);
    virtual bool shouldGiveUpMaybe();
    virtual bool findAttackReactionTarget(TargetInfo* target, NextState& next);
    virtual bool findInitialTarget(TargetInfo* target, NextState& next);
    virtual bool shouldIgnoreNoticeMessagesMaybe();

    /// Records the notice position and notifies actors linked to this AI's actor if it is close
    /// enough to its home position.
    void recordNoticePosAndNotifyLinkedActorsIfNearHome(const sead::Vector3f* pos);

    /// Finds an awareness source matching @a filter and the notice kind @a notice_kind.
    ksys::act::AwarenessSource* findAwarenessInstanceForNotice(bool x,
                                                               ksys::act::AwarenessFilter* filter,
                                                               s32 notice_kind, bool y);

    /// Tests the target's position and, unless @a target_only, the actor's own (0x710039db34).
    bool isTargetOutsideTerritory(bool target_only);

    /// Returns the territory radius to use for the actor referenced by @a link, which depends
    /// on whether the target is an NPC, the player or a non-living creature.
    f32 getTerritoryAreaForTarget(ksys::act::BaseProcLink* link) const;

protected:
    // aitree_variable at offset 0x38
    int* mPlayerSoundSealRefCount_a{};
    // aitree_variable at offset 0x40
    int* mSealNoPlayerAwnRequestCount_a{};
    // Members between the aitree_variables and the static params are not modelled yet.
    u8 _48[0x28];  // 0x48
    // static_param at offset 0x70
    const int* mWeaponIdx_s{};
    // static_param at offset 0x78
    const int* mSoundLostTimer_s{};
    // static_param at offset 0x80
    const int* mNoActionReactTimeMin_s{};
    // static_param at offset 0x88
    const int* mNoActionReactTimeMax_s{};
    // static_param at offset 0x90
    const float* mTerritoryArea_s{};
    // static_param at offset 0x98
    const float* mNpcTerritoryArea_s{};
    // static_param at offset 0xa0
    const float* mNoPlayerTerritoryArea_s{};
    // static_param at offset 0xa8
    const float* mSpreadDist_s{};
    // static_param at offset 0xb0
    const float* mEnlargeAwnRatio_s{};
    // static_param at offset 0xb8
    const float* mNoticeTerrorLevel_s{};
    // static_param at offset 0xc0
    const float* mSpeadDist2_s{};
    // static_param at offset 0xc8
    const float* mHomePosRadius_s{};
    // static_param at offset 0xd0
    const float* mSubsTerritoryArea_s{};
    // static_param at offset 0xd8
    const float* mLostExtinguishFireDist_s{};
    // static_param at offset 0xe0
    const float* mShortRangeTerritoryArea_s{};
    // static_param at offset 0xe8
    const float* mCloseRangeTerritoryArea_s{};
    // static_param at offset 0xf0
    const float* mPressBreakObject_s{};
    // static_param at offset 0xf8
    const float* mTerritoryHeight_s{};
    // static_param at offset 0x100
    const bool* mIsMindDoubtTarget_s{};
    // static_param at offset 0x108
    sead::SafeString mFortressTag_s{};
    // map_unit_param at offset 0x118
    const float* mTerritoryArea_m{};
    // The remaining members (notice senders/receivers, target info, ...) are not modelled yet.
    u8 _120[0x3ac - 0x120];  // 0x120
    /// State bits cleared on entering the wait and anger states.
    u32 mStateFlags{};       // 0x3ac
    u8 _3b0[0x3d0 - 0x3b0];  // 0x3b0
};

}  // namespace uking::ai
