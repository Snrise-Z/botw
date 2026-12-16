#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class DungeonMoveTagCont : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(DungeonMoveTagCont, ksys::act::ai::Ai)
public:
    explicit DungeonMoveTagCont(const InitArg& arg);
    ~DungeonMoveTagCont() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // map_unit_param at offset 0x38
    const float* mMoveDis_m{};
    // map_unit_param at offset 0x40
    const float* mReturnDisFromCurrentPos_m{};
    // map_unit_param at offset 0x48
    const float* mReturnSpeedFromCurrentPos_m{};

    enum : s8 {
        /// The tag is at the dungeon's initial position.
        AtInitial = 0,
        /// The tag is at the position it moved to, waiting for the gimmick to succeed.
        AtDestination = 1,
        /// The tag is moving away from its initial position.
        MovingToDestination = 2,
        /// The gimmick succeeded and the tag is moving back, or has already returned.
        Returning = 3,
    };

    s8 mState = AtInitial;  // 0x50
    /// Last observed value of Actor::checkBasicSig(), used to detect changes.
    bool mPrevBasicSig = false;  // 0x51

    /// Changes to the "戻る" child, moving back by @a dis at @a speed.
    void changeToReturnChild(f32 dis, f32 speed);
};
KSYS_CHECK_SIZE_NX150(DungeonMoveTagCont, 0x58);

}  // namespace uking::ai
