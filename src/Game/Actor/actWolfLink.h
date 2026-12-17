#pragma once

#include <container/seadBuffer.h>
#include <container/seadSafeArray.h>
#include <prim/seadBitFlag.h>
#include "Game/Actor/System/actTgtHitFilterCallback.h"
#include "Game/Actor/actEnemy.h"
#include "Game/Actor/actMessageSender.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/System/Timer.h"

namespace uking::act {

class WolfLink : public Enemy {
    SEAD_RTTI_OVERRIDE(WolfLink, Enemy)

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

    /// Looks for a target for Wolf Link to attack among the actors it is aware of.
    /// @param search_range maximum distance from Wolf Link and from the player.
    /// @param sensor_type the awareness sensor to search (0x539 means "battle search").
    /// @param search_type which kind of actor to look for (1 = enemy, 2 = captured, 3 = prey,
    ///                    4 = animal).
    /// @param priority how acceptable candidates are compared (0 = first match).
    bool searchWolfLinkTarget(f32 search_range, s32 sensor_type, s32 search_type, s32 priority);

    /// Resets the Wolf Link timer with the given index.
    void resetTimer(s32 index);

    /// Sets the rate of the Wolf Link timer with the given index; zero stops the timer.
    void setTimerRate(s32 index, f32 rate) { mTimers[index].rate = rate; }

    /// Records @a link as a target that Wolf Link must not attack for a while.
    void addRestrictedTarget(ksys::act::BaseProcLink* link, s32 type);

    /// Returns whether the current target may not be attacked for a while.
    bool isCurrentTargetRestricted() const;

    /// Returns the restriction type of the current target, or 0 if it is not restricted.
    u32 getCurrentTargetRestrictedType() const;

    /// Drops the current target.
    void clearTarget();

private:
    /// An actor that Wolf Link must not attack, keyed by actor id.
    struct RestrictedTarget {
        /* 0x00 */ u8 _0[0xc];
        /* 0x0c */ u32 mActorId;
        /* 0x10 */ u8 _10[0x10];
        /* 0x20 */ u32 mType;
        /* 0x24 */ u8 _24[4];
    };
    KSYS_CHECK_SIZE_NX150(RestrictedTarget, 0x28);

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
            if (id == actor_id)
                return mid;
            if (id < actor_id)
                lo = mid + 1;
            else
                hi = mid;
        }

        if (mRestrictedTargets(lo).mActorId == actor_id)
            return lo;
        return -1;
    }

    /// The remaining Enemy members between 0x14c8 and 0x14f8 are not modelled yet.
    /* 0x14c8 */ u8 _14c8[0x30];
    /// Timers used for Wolf Link's cooldowns; index 5 is the retarget cooldown.
    /* 0x14f8 */ sead::SafeArray<ksys::Timer, 19> mTimers;
    /* 0x15e0 */ u8 _15e0[0x1608 - 0x15e0];
    /// Actors that must not be attacked, sorted by actor id.
    /* 0x1608 */ sead::Buffer<RestrictedTarget> mRestrictedTargets;
    /// The search type used for the current target.
    /* 0x1618 */ s32 mSearchType;
    /* 0x161c */ u8 _161c[0x1620 - 0x161c];
    /* 0x1620 */ SetTargetMessageSender mSetTargetMessageSender;
    /* 0x1638 */ ClearTargetMessageSender mClearTargetMessageSender;
    /* 0x1650 */ u8 _1650[0x168c - 0x1650];

public:
    /// Wolf Link's current and maximum life, tracked separately from the base enemy life.
    /* 0x168c */ s32 mLife = 0;
    /* 0x1690 */ s32 mMaxLife = 0;

private:
    /* 0x1694 */ u8 _1694[0x1698 - 0x1694];

public:
    /// State flags of the Wolf Link actor; bit 2 is set while Wolf Link is invincible, bit 13
    /// while the current target is reachable.
    /* 0x1698 */ sead::BitFlag16 mFlags;

private:
    /* 0x169a */ u8 _169a[0x16a0 - 0x169a];
};
KSYS_CHECK_SIZE_NX150(WolfLink, 0x16a0);

}  // namespace uking::act
