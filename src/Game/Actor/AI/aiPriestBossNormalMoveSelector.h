#pragma once

#include "Game/Actor/AI/aiPriestBoss.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class PriestBossNormalMoveSelector : public PriestBoss {
    SEAD_RTTI_OVERRIDE(PriestBossNormalMoveSelector, PriestBoss)
public:
    explicit PriestBossNormalMoveSelector(const InitArg& arg);
    ~PriestBossNormalMoveSelector() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // dynamic_param at offset 0x40
    sead::Vector3f* mMoveTargetPos_d{};
    // 0x48: no function of this class reads or writes this; the constructor zeroes it.
    u8 _48[8]{};
    /// Index of this selector's actor in the meta AI unit's entry actor list, or -1 if it has none.
    s32 mEntryIndex{-1};  // 0x50
};
KSYS_CHECK_SIZE_NX150(PriestBossNormalMoveSelector, 0x58);

}  // namespace uking::ai
