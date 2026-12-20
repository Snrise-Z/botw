#pragma once

#include "Game/Actor/AI/aiEnemyNormal.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class AwnSeal : public EnemyNormal {
    SEAD_RTTI_OVERRIDE(AwnSeal, EnemyNormal)
public:
    explicit AwnSeal(const InitArg& arg);
    ~AwnSeal() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
    // static_param at offset 0x3d0
    const bool* mSealedSight_s{};
    // static_param at offset 0x3d8
    const bool* mSealedHearing_s{};
    // static_param at offset 0x3e0
    const bool* mSealedTerror_s{};
    // static_param at offset 0x3e8
    const bool* mSealedWorry_s{};

    /// The child the seal was applied for. The awareness sensors are sealed again when the
    /// current child changes away from it.
    /* 0x3f0 */ ksys::act::ai::ActionBase* mSealedChild{};
    /// Bitmask of the awareness sensors (sight, hearing, sense, worry) that were enabled when
    /// the seal was applied.
    /* 0x3f8 */ u8 mEnabledSensorMask{};
};

}  // namespace uking::ai
