#pragma once

#include <container/seadBuffer.h>
#include <container/seadSafeArray.h>
#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include <random/seadGlobalRandom.h>
#include "Game/Actor/System/actTgtHitFilter.h"
#include "Game/Actor/System/actTgtHitFilterCallback.h"
#include "Game/Actor/actEnemy.h"
#include "Game/Actor/actMessageSender.h"
#include "Game/Actor/actRainStopsASKeyState.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectWolfLink.h"
#include "KingSystem/System/StatisticsMgr.h"
#include "KingSystem/System/Timer.h"

namespace ksys::res {
class GParamListObjectWolfLink;
}

namespace uking::ai {
class WolfLinkChainAttack;
}

namespace uking::act {

class ClothReactionUnit;

// NON_MATCHING: the RTTI check helper is referenced by its own symbol rather than the original's
// address; the runtime type check itself is identical.
class WolfLink : public Enemy {
    SEAD_RTTI_OVERRIDE(WolfLink, Enemy)

    friend class uking::ai::WolfLinkChainAttack;

public:
    /// Sends a message that tells an actor to start targeting Wolf Link.
    class SetTargetMessageSender : public MessageSender {
    public:
        explicit SetTargetMessageSender(ksys::act::Actor& actor)
            : MessageSender(&actor.getMessageTransceiver(), cMessageType) {}

        void* getUserData() override;

    private:
        static constexpr u32 cMessageType = 0x080000af;
    };

    /// Sends a message that tells an actor to stop targeting Wolf Link.
    class ClearTargetMessageSender : public MessageSender {
    public:
        explicit ClearTargetMessageSender(ksys::act::Actor& actor)
            : MessageSender(&actor.getMessageTransceiver(), cMessageType) {}

        void* getUserData() override;

    private:
        static constexpr u32 cMessageType = 0x080000b0;
    };

    /// Hit filter that vetoes hits from bodies on the SensorAttackPlayer contact layer.
    class SensorAttackPlayerFilter : public TgtHitFilterCallback {
    public:
        bool invoke(const sead::Vector3f& position, const sead::Vector3f& direction,
                    const ksys::phys::MaterialMask& material_mask_a,
                    const ksys::phys::MaterialMask& material_mask_b, ksys::phys::RigidBody* body_a,
                    ksys::phys::RigidBody* body_b, AtkSensor* attack_sensor,
                    TgtSensor* target_sensor) override;
    };

    /// An actor that Wolf Link must not attack for a while, keyed by actor id.
    struct RestrictedTarget {
        /* 0x00 */ ksys::Timer mTimer;
        /* 0x0c */ u32 mActorId = -1;
        /* 0x10 */ ksys::act::BaseProcLink mLink;
        /* 0x20 */ s32 mType = 0;
        /* 0x24 */ u8 mFlag = 0;
    };
    KSYS_CHECK_SIZE_NX150(RestrictedTarget, 0x28);

    explicit WolfLink(const ksys::act::BaseProc::CreateArg& arg);
    ~WolfLink() override;

    static WolfLink* construct(const ksys::act::BaseProc::CreateArg& arg, sead::Heap* heap);

    InitResult init_() override;
    bool prepareInit_(sead::Heap* heap, ksys::act::BaseProc::PrepareArg& arg) override;
    void onPreDeleteStart_(PrepareArg& arg) override;
    void preDelete2_(const ksys::act::BaseProc::PreDeleteArg& arg) override;
    void preCalc() override;
    bool shouldUnload(u32* out_reason) override;
    bool startPreparingForPreDelete_() override;
    bool handleActorMessage(const ksys::Message* message) override;

    /// Looks for a target for Wolf Link to attack among the actors it is aware of.
    /// @param search_range maximum distance from Wolf Link and from the player.
    /// @param sensor_type the awareness sensor to search (0x539 means "battle search").
    /// @param search_type which kind of actor to look for (1 = enemy, 2 = captured, 3 = prey,
    ///                    4 = animal).
    /// @param priority how acceptable candidates are compared (0 = first match).
    bool searchWolfLinkTarget(f32 search_range, s32 sensor_type, s32 search_type, s32 priority);

    /// Resets the Wolf Link timer with the given index; kept out of line so that its callers
    /// emit a call, as in the original.
    [[gnu::noinline]] void resetTimer(s32 index);

    /// Sets the rate of the Wolf Link timer with the given index; zero stops the timer.
    __attribute__((always_inline)) void setTimerRate(s32 index, f32 rate) {
        mTimers[index].rate = rate;
    }

    /// Returns the value of the Wolf Link timer with the given index.
    __attribute__((always_inline)) f32 getTimerValue(s32 index) const {
        return mTimers[index].value;
    }

    /// Makes Wolf Link invincible; @a start_timer starts the invincibility timer.
    void startInvincible(bool is_start, bool start_timer);

    /// Stops Wolf Link from being invincible.
    void endInvincible();

    /// Initialises Wolf Link's life from the value requested by the Wolf Link manager.
    void initLife() override;

    /// Records @a link as a target that Wolf Link must not attack for a while.
    void addRestrictedTarget(ksys::act::BaseProcLink* link, s32 type);

    /// Returns whether the current target may not be attacked for a while.
    bool isCurrentTargetRestricted();

    /// Returns the restriction type of the actor linked by @a link, or 0 if it is not restricted.
    /// Kept out of line so that callers emit a call, as in the original.
    [[gnu::noinline]] u32 getRestrictedTargetType(ksys::act::BaseProcLink* link);

    /// Returns the restriction type of the current target, or 0 if it is not restricted.
    u64 getCurrentTargetRestrictedType();

    /// Returns Wolf Link's maximum HP.
    s32 getMaxHp() override;

    /// Returns Wolf Link's defense power, derived from its heart level.
    s32 getDefensePower();

    /// Returns Wolf Link's base attack power, derived from its heart level.
    s32 getBaseAtkPower() override;

    /// Adds a random amount to the chain attack charge, taking the power-up food bonus into
    /// account, and clamps the result to [0, 100].
    void chargeChainAttack() {
        const auto* param = getParam()->getRes().mGParamList->getWolfLink();
        f32 charge = sead::GlobalRandom::instance()->getF32Range(
            param->mChainAttackChargeMin.ref(), param->mChainAttackChargeMax.ref());
        if (mFlags.isOnBit(12))
            charge += param->mPowerUpFoodChainAttackCharge.ref();
        charge += mChainAttackCharge;
        mChainAttackCharge = sead::Mathf::clamp(charge, 0.0f, 100.0f);
    }

    /// Drops the current target.
    void clearTarget();

    /// Returns the point on the current target's ellipsoid that faces Wolf Link.
    sead::Vector3f getTargetSurfacePoint();

    /// Makes Wolf Link's bone control look at @a pos when it is close enough to it; a
    /// non-positive @a neck_and_eye_ratio or @a spine_rot_rate is left unchanged.
    void setBoneControlLookAtPosIfNear(const sead::Vector3f* pos, f32 neck_and_eye_ratio,
                                       f32 spine_rot_rate);

    /// Stops Wolf Link's bone control from looking at a target.
    void clearBoneControlLookAt();

private:
    /// Expires the restrictions on targets that can be attacked again, and re-sorts the list.
    void updateRestrictedTargets();

    /// Ends invincibility and the power-up food effect once their timers have run out, and
    /// updates the attack-attitude animation state flag.
    void updateInvincibleAndPowerUpTimers();

    /// Samples the "player safety restart" statistics and records a safe respawn position when
    /// Wolf Link is on the ground.
    void updateSafeRestartPos();

    /// Updates the flag that records whether the current target can be reached on the nav mesh.
    void updateTargetReachableFlag();

    /// Drives the tackle attack state machine from the animation sequence events.
    void updateTackleAttackMaybe();

    /// Starts a tackle attack against the current target.
    void startTackleAttackMaybe();

    /// Returns the index of the restricted target with the given actor id, or -1 if there is none.
    s32 findRestrictedTargetIndex(u32 actor_id) const {
        const s32 size = mRestrictedTargets.size();
        if (size == 0)
            return -1;

        s32 lo = 0;
        s32 hi = size - 1;
        while (lo < hi) {
            const s32 mid = (lo + hi) / 2;
            const u32 id = mRestrictedTargets(mid).mActorId;
            if (id < actor_id)
                lo = mid + 1;
            else if (id > actor_id)
                hi = mid;
            else
                return mid;
        }

        if (mRestrictedTargets(lo).mActorId == actor_id)
            return lo;
        return -1;
    }

    /// Tracks the "RainStops" animation key.
    /* 0x14c8 */ RainStopsASKeyState mRainStopsASKeyState;
    /// Timers used for Wolf Link's cooldowns; index 5 is the retarget cooldown.
    /* 0x14f8 */ sead::SafeArray<ksys::Timer, 19> mTimers{};
    /// Hit filter callback that ignores SensorAttackPlayer hits.
    /* 0x15e0 */ SensorAttackPlayerFilter mSensorAttackPlayerFilter;
    /// Entry that attaches mSensorAttackPlayerFilter to Wolf Link's attack component.
    /* 0x15e8 */ TgtHitFilter mSensorAttackPlayerFilterEntry;
    /// Actors that must not be attacked.
    /* 0x1608 */ sead::Buffer<RestrictedTarget> mRestrictedTargets{};
    /// The search type used for the current target.
    /* 0x1618 */ s32 mSearchType = 0;
    /* 0x161c */ u8 _161c[4];
    /* 0x1620 */ SetTargetMessageSender mSetTargetMessageSender;
    /* 0x1638 */ ClearTargetMessageSender mClearTargetMessageSender;
    /// The "player safety restart" statistic used to track where Wolf Link went.
    /* 0x1650 */ ksys::StatisticsMgr::Stats* mPlayerSafetyStats{};
    /// Wolf Link's position when the "player safety restart" statistic was last sampled.
    /* 0x1658 */ sead::Vector3f mLastPlayerSafetyPos{0.0f, 0.0f, 0.0f};
    /* 0x1664 */ u8 _1664[4];
    /// Wolf Link's position when it was created.
    /* 0x1668 */ sead::Vector3f mHomePos{0.0f, 0.0f, 0.0f};
    /// The position Wolf Link should respawn at.
    /* 0x1674 */ sead::Vector3f mRespawnPos{0.0f, 0.0f, 0.0f};
    /// Cached Wolf Link general parameters.
    /* 0x1680 */ const ksys::res::GParamListObjectWolfLink* mWolfLinkParam{};
    /// The charge accumulated by chain attacks, in the range [0, 100].
    /* 0x1688 */ f32 mChainAttackCharge{};

public:
    /// Life requested for Wolf Link before initLife() consumes it; -1 means "not requested".
    /* 0x168c */ s32 mLife = -1;
    /// Wolf Link's maximum life.
    /* 0x1690 */ s32 mMaxLife = 12;

private:
    /// Number of restricted target slots that have been used.
    /* 0x1694 */ s32 mNumRestrictedTargets = 0;

public:
    /// State flags of the Wolf Link actor; bit 0 is set while a tackle attack is active, bit 2
    /// while Wolf Link is invincible, bit 3 while the bone control is looking at a target, bit 4
    /// while the attention system is pointing at Wolf Link, bit 8 while the animal line of sight
    /// selector has reduced the gear, bit 9 while the attack attribute should be chosen from the
    /// target and bit 13 while the current target is reachable.
    /* 0x1698 */ sead::BitFlag16 mFlags;

private:
    /// Number of times a critical hit against a Stalfos has been rolled for without succeeding;
    /// it lowers the chance of the next roll.
    /* 0x169a */ u8 mVSStalfosCritCounter{};
};
KSYS_CHECK_SIZE_NX150(WolfLink, 0x16a0);

/// Orders restricted targets by actor id for the sorted search over them.
s32 compareWolfLinkRestrictedTargetActorId(const WolfLink::RestrictedTarget* a,
                                           const WolfLink::RestrictedTarget* b);

}  // namespace uking::act
