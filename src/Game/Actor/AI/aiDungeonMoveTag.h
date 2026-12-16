#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class DungeonMoveTag : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(DungeonMoveTag, ksys::act::ai::Ai)
public:
    explicit DungeonMoveTag(const InitArg& arg);

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // map_unit_param at offset 0x38
    const float* mInitDgnMoveDis_m{};
    // map_unit_param at offset 0x40
    const float* mMoveDis_m{};

    enum : s8 {
        /// The tag is at the dungeon's initial position.
        AtInitial = 0,
        /// The tag is at the position it moved to.
        AtDestination = 1,
        /// The tag is moving away from its initial position.
        MovingToDestination = 2,
        /// The tag is moving back to its initial position.
        MovingToInitial = 3,
    };

    s8 mState = AtInitial;  // 0x48
    /// Last observed value of Actor::checkBasicSig(), used to detect changes.
    bool mPrevBasicSig = false;  // 0x49
};
KSYS_CHECK_SIZE_NX150(DungeonMoveTag, 0x50);

}  // namespace uking::ai
