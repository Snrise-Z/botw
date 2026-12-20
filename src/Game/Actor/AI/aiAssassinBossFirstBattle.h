#pragma once

#include <container/seadBuffer.h>
#include "Game/Actor/AI/aiEnemyBattle.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::action {
class MessageSenderBallOperateMaybe;
}

namespace uking::ai {

class AssassinBossFirstBattle : public EnemyBattle {
    SEAD_RTTI_OVERRIDE(AssassinBossFirstBattle, EnemyBattle)
public:
    explicit AssassinBossFirstBattle(const InitArg& arg);
    ~AssassinBossFirstBattle() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    bool isTargetInAttackAngle() override;
    bool isReadyToAttack() override;

protected:
    void calc_() override;

    /// Sends @a command to every iron ball parts actor, asking it to wait for @a wait_time frames.
    void notifyPartsActorsState(s32 command, s32 wait_time);

    /// Returns the distance to the enemy target, ignoring the vertical component.
    f32 calcTargetDistXZ() const;

    // static_param at offset 0x90
    const int* mIronBallNum_s{};
    // static_param at offset 0x98
    const float* mGuardAngle_s{};
    // static_param at offset 0xa0
    const float* mAttackInterseptDist_s{};
    // static_param at offset 0xa8
    sead::SafeString mIronBallKeyName_s{};

    /// One message sender per iron ball, set up by init_.
    sead::Buffer<uking::action::MessageSenderBallOperateMaybe> mSenders{};  // 0xb8
    // 0xc8 (unused: only zero-initialised by the constructor)
    s32 _c8{};
    // 0xcc, 0xd0: stored by enter_ (10 and 15) but never read by any function in the binary; their
    // purpose is unknown.
    s32 mWaitFrameMin{};
    s32 mWaitFrameMax{};
};
KSYS_CHECK_SIZE_NX150(AssassinBossFirstBattle, 0xd8);

}  // namespace uking::ai
