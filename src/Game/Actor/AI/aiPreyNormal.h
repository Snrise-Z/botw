#pragma once

#include <math/seadVector.h>
#include "Game/Actor/AI/aiMessageReceiverPreyDead.h"
#include "Game/Actor/AI/aiMessageReceiverTargetNotice.h"
#include "Game/Actor/AI/aiMessageSenderPreyDead.h"
#include "Game/Actor/Action/actionMessageSenderTargetNotice.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessFilter.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSourceHolder.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

class PreyNormal : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(PreyNormal, ksys::act::ai::Ai)
public:
    explicit PreyNormal(const InitArg& arg);
    ~PreyNormal() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Matches awareness sources that refer to the player actor; used to pick the prey's awareness
    /// target.
    class IsPlayerActorFilter : public ksys::act::AwarenessFilter {
    public:
        IsPlayerActorFilter() = default;

        bool isMatch(ksys::act::AwarenessSource* source) override;
    };
    KSYS_CHECK_SIZE_NX150(IsPlayerActorFilter, 0x28);

    /// Returns whether the prey should switch to the escape state right now.
    virtual bool shouldEscapeAndSetTargetPos();
    /// Returns whether the tracked player has been dashing nearby recently.
    virtual bool isPlayerDashingNearbyRecently();
    /// Advances the "new food" timer and returns whether it has expired.
    virtual bool updateNewFoodTimerAndCheckExpired();
    /// Looks for an item the player put down inside the view cone.
    virtual bool findPlayerPutItemInSight(ksys::act::BaseProcLink& link);
    /// Returns whether the current interest target can be reached.
    virtual bool isInterestTargetReachable();
    /// Returns whether @a pos is inside a no-entry area the prey must not walk into.
    virtual bool isPosInNoEntryArea(const sead::Vector3f& pos);
    /// Returns whether the prey is currently wandering.
    virtual bool isWandering();
    /// Changes to the roaming child.
    virtual bool tryChangeToRoam();
    /// Returns whether the prey has a reason to escape on its own.
    virtual bool shouldEscapeByOwnReason();
    /// Returns the awareness source of the given type, or null.
    virtual ksys::act::AwarenessSource* findAwarenessSourceByType(s32 type);

    /// Refreshes the awareness target from the awareness sensors.
    void updateAwarenessTarget();
    /// Changes to the escape child.
    bool tryChangeToEscape();
    /// Changes to the battle child or the escape child.
    bool tryChangeToBattleOrEscape();
    /// Changes to the roaming child; the implementation shared by the tryChangeToRoam override.
    bool tryChangeToRoamImpl();
    /// Changes to the damage escape child if the prey is being attacked up close.
    bool changeToDamageEscapeIfNeeded();
    /// Changes to the battle child.
    bool tryChangeToBattle();
    /// Changes to the damage escape child.
    bool changeToDamageEscape();
    /// Returns whether the tracked player is close enough for the prey to start fighting.
    bool isTrackedPlayerInChangeBattleRange();
    /// Changes to the target reaction child.
    void tryChangeToTargetReaction();
    /// Changes to the notice child.
    void tryChangeToNotice();
    /// Changes to the attention child.
    void tryChangeToAttention();
    /// Changes to the turn-around child.
    void changeToTurnAroundChild();
    /// Changes to the "interest target found" child.
    void changeToFindInterestTargetChild();
    /// Selects the awareness source the prey should react to, or null.
    ksys::act::AwarenessSource* selectThreatSourceMaybe();
    /// Returns whether the player is aiming or throwing something in range of @a link.
    bool isPlayerAimingOrThrowingInRange(ksys::act::BaseProcLink* link);
    /// Updates the awareness sensor ranges from the current state.
    void updateAwarenessSensorRange();

    // static_param at offset 0x38
    const float* mChangeBattleStateRadius_s{};
    // static_param at offset 0x40
    const float* mCounterAttackRadius_s{};
    // static_param at offset 0x48
    const float* mCounterAttackRate_s{};
    // static_param at offset 0x50
    const float* mAddCautionLevelVal_s{};
    // static_param at offset 0x58
    const float* mAutoReduceCautionLevelVal_s{};
    // static_param at offset 0x60
    const float* mLimitOverReduceCautionLevelVal_s{};
    // static_param at offset 0x68
    const float* mAwnRangeScaleWhenAttention_s{};
    // static_param at offset 0x70
    const float* mTargetLostTime_s{};
    // static_param at offset 0x78
    const float* mAllowRoarRadius_s{};
    // static_param at offset 0x80
    const float* mEscapeWaterFlowLimit_s{};
    // static_param at offset 0x88
    const float* mNewFoodAddTime_s{};
    // static_param at offset 0x90
    const bool* mIsUseEscapeState_s{};
    // static_param at offset 0x98
    const bool* mIsPositiveAttacker_s{};
    // static_param at offset 0xa0
    const bool* mIsSearchTarget_s{};
    // static_param at offset 0xa8
    const bool* mIsEmitForceEscapeSignal_s{};
    // static_param at offset 0xb0
    const bool* mIsReceivedForceEscapeSignal_s{};
    // static_param at offset 0xb8
    const bool* mIsCheckSandStorm_s{};
    // map_unit_param at offset 0xc0
    const bool* mIsLocatorCreate_m{};
    // map_unit_param at offset 0xc8
    const bool* mEnableNoEntryAreaCheck_m{};

    /// This AI's actor, cast to an enemy.
    /* 0xd0 */ uking::act::Enemy* mEnemy{};
    /* 0xd8 */ ksys::act::AwarenessInstance* mAwareness{};
    /// Position of the current target (dynamic parameter "TargetPos").
    /* 0xe0 */ sead::Vector3f mTargetPos;
    /* 0xec */ u8 _ec[4];
    /// Awareness source the prey currently reacts to.
    /* 0xf0 */ ksys::act::AwarenessSource* mAwarenessTarget{};
    /* 0xf8 */ s32 mAwarenessTargetState{};
    /// How the current target was acquired.
    /* 0xfc */ s32 mTargetState{};
    /* 0x100 */ s32 mTargetType{};
    /* 0x104 */ f32 mTargetTerrorLevel{};
    /* 0x108 */ f32 mTargetNoticeLevel{};
    /* 0x10c */ u8 _10c[4];

    /// Counts down the interval between automatic caution-level reductions.
    /* 0x110 */ ksys::Timer mCautionTimer;
    /// Counts down before the prey picks a new roaming destination.
    /* 0x11c */ ksys::Timer mRoamTimer;
    /// Limits how often the awareness sensor range may be changed.
    /* 0x128 */ ksys::Timer mAwarenessRangeTimer;
    /* 0x134 */ ksys::Timer mTargetLostTimer;
    /* 0x140 */ ksys::Timer mNewFoodTimer;
    /* 0x14c */ ksys::Timer mTargetAttentionTimer;
    /* 0x158 */ ksys::Timer mEnvWaitTimer;
    /// Position read from the character controller when entering the state.
    /* 0x164 */ sead::Vector3f mCharacterPos;

    /// Link to the food item the prey is interested in.
    /* 0x170 */ ksys::act::BaseProcLink mFoodLink;
    /// Whether the prey starts by waiting at its locator before it begins to roam.
    /* 0x180 */ bool mIsLocator{};
    /// Whether the prey should force itself to flee when the sandstorm signal is active.
    /* 0x181 */ bool mForceEscape{};
    /// Whether another actor told the prey to escape through a force-escape signal.
    /* 0x182 */ bool mIsReceivedForceEscapeSignal{};
    /// Whether the prey is currently being ridden by an enemy.
    /* 0x183 */ bool mIsRiddenByEnemy{};
    /// Alternates which kind of threat source the prey searches for when none is found.
    /* 0x184 */ bool mThreatSourceToggle{};
    /* 0x185 */ u8 _185[3];
    /// Index of the name source used to identify the item found near the player.
    /* 0x188 */ s32 mItemSearchAttempt{};
    /// Whether the awareness sensor range was overridden and still has to be restored.
    /* 0x18c */ bool mAwarenessRangeScaled{};
    /// Whether the prey was already in the turn-around child when it entered it again.
    /* 0x18d */ bool mWasInTurnAroundChild{};
    /* 0x18e */ bool mEnvWaitActive{};
    /* 0x18f */ u8 _18f[1];

    /// Position the prey must stay near during the battle state.
    /* 0x190 */ sead::Vector3f mBattleStartPos;
    /* 0x19c */ u8 _19c[0x2c];

    /// Sends notices to other actors about the target the prey is watching.
    /* 0x1c8 */ action::MessageSenderTargetNotice mTargetNoticeSender;

    /* 0x1f8 */ MessageReceiverTargetNotice mNoticeReceiver;
    /* 0x240 */ u8 _240[8];
    /// Link to the actor the prey is currently targeting.
    /* 0x248 */ ksys::act::BaseProcLink mTargetLink;
    /// Gates the predator link update used while roaming.
    /* 0x258 */ ksys::Timer mPredatorLinkTimer;
    /* 0x264 */ ksys::Timer mTargetReactionTimer;
    /// Whether the prey treats positive (non-enemy) actors as attackers.
    /* 0x270 */ bool mIsPositiveAttacker{};
    /* 0x271 */ u8 _271[7];

    /* 0x278 */ MessageSenderPreyDead mPreyDeadSender;
    /// The receiver for the "prey dead" message and the state that comes with it.
    /* 0x2c0 */ MessageReceiverPreyDead mPreyDeadReceiver;

    /// Interval between the force-escape signals sent to aware prey during a sandstorm.
    /* 0x328 */ ksys::Timer mForceEscapeSignalTimer;
    /// Counts down how long a sandstorm keeps forcing escape signals to be sent.
    /* 0x334 */ ksys::Timer mSandStormTimer;
};
KSYS_CHECK_SIZE_NX150(PreyNormal, 0x340);

}  // namespace uking::ai
