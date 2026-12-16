#pragma once

#include <math/seadVector.h>

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class AssassinBossFirstBattleMove : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(AssassinBossFirstBattleMove, ksys::act::ai::Ai)
public:
    explicit AssassinBossFirstBattleMove(const InitArg& arg);
    ~AssassinBossFirstBattleMove() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool isFailed() const override;
    bool isFinished() const override;
    bool isChangeable() const override;

protected:
    void calc_() override;

    /// Returns the XZ distance between @a pos and the anchor position.
    f32 calcDistToAnchorXZ(const sead::Vector3f& pos) const;
    /// Returns the XZ distance between the anchor position and the point CheckTargetDist away
    /// from the enemy target towards this AI's actor.
    f32 calcAnchorDistXZ() const;
    /// Stores in @a out the position at CheckTargetDist to the side of the enemy target, on the
    /// side that is within the valid distance range of the anchor position.
    void calcSideApproachPos(sead::Vector3f* out);
    /// Resolves the position of the anchor named by AnchorName, or the actor's home position if
    /// there is no such anchor.
    void resolveAnchorPos();
    void changeToStraightLineApproachBlocked();

    // static_param at offset 0x38
    const float* mDistXZ_s{};
    // static_param at offset 0x40
    const float* mCheckTargetDist_s{};
    // static_param at offset 0x48
    const float* mTooFarXZ_s{};
    // static_param at offset 0x50
    sead::SafeString mAnchorName_s{};

    // 0x60
    f32 mWaitTimer{};
    // 0x64
    s32 mWaitFrameMin{};
    // 0x68
    s32 mWaitFrameMax{};
    // 0x6c
    sead::Vector3f mAnchorPos{};
};
KSYS_CHECK_SIZE_NX150(AssassinBossFirstBattleMove, 0x78);

}  // namespace uking::ai
