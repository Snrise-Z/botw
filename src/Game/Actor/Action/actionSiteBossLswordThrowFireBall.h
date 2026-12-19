#pragma once

#include <math/seadVector.h>
#include <prim/seadSafeString.h>

#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

class SiteBossLswordThrowFireBall : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(SiteBossLswordThrowFireBall, ksys::act::ai::Action)
public:
    explicit SiteBossLswordThrowFireBall(const InitArg& arg);
    ~SiteBossLswordThrowFireBall() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    /// The number of fire ball slots: one for every child device plus one for the parts actor.
    static constexpr s32 cNumFireBallLinks = 0x15;

protected:
    void calc_() override;

    /// The throw data that is sent to one fire ball child device actor or parts actor.
    struct FireBallLinkEntry {
        // 0x00: position the fire ball is thrown at
        sead::Vector3f mTargetPos;
        // 0x0c: rotation offset of the fire ball; always sent as zero
        sead::Vector3f mRotOffset;
        // 0x18: link to the actor the fire ball is thrown at
        ksys::act::BaseProcLink mTargetActor;
        // 0x28: initial velocity of the fire ball
        f32 mInitVelocity = 0;
        // 0x30: bind node name of the throw message payload
        sead::FixedSafeString<32> mName;
    };
    KSYS_CHECK_SIZE_NX150(FireBallLinkEntry, 0x68);

    /// Holds the throw data of every fire ball slot.
    class FireBallLinks {
    public:
        ~FireBallLinks();

        FireBallLinkEntry mEntries[cNumFireBallLinks];
    };
    KSYS_CHECK_SIZE_NX150(FireBallLinks, 0x888);

    /// Hands the fire ball child device at @a index its bind node and message slot.
    void sendParamToChild(ksys::act::BaseProcLink* link, s32 index);
    /// Sends the throw messages to every fire ball child device or to the parts actor.
    void sendThrowFireBallMessages();
    /// Sends the throw message for the fire ball slot at @a index.
    void sendThrowFireBallMessage(f32 velocity_scale, ksys::act::BaseProcLink* link,
                                  const sead::Vector3f& target_pos, s32 index);

    // static_param at offset 0x20
    const float* mInitVelocity_s{};
    // static_param at offset 0x28
    const float* mFireBallAng_s{};
    // static_param at offset 0x30
    const bool* mIsThrowAll_s{};
    // static_param at offset 0x38
    sead::SafeString mThrowASName_s{};
    // static_param at offset 0x48
    sead::SafeString mBindNodeName_s{};
    // dynamic_param at offset 0x58
    bool* mIsThrowChildDevice_d{};
    // dynamic_param at offset 0x60
    sead::SafeString mPartsName_d{};
    // dynamic_param at offset 0x70
    sead::Vector3f* mTargetPos_d{};
    // dynamic_param at offset 0x78
    ksys::act::BaseProcLink* mTargetActor_d{};
    // 0x80: set once the throw messages have been sent
    bool mHasThrownFireBalls = false;
    // 0x88: throw data of the individual fire ball slots
    FireBallLinks mFireBallLinks;
};

KSYS_CHECK_SIZE_NX150(SiteBossLswordThrowFireBall, 0x910);

}  // namespace uking::action
