#pragma once

#include "Game/Actor/AI/aiLargeCannonRoot.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class RemainElectricCannonRoot : public LargeCannonRoot {
    SEAD_RTTI_OVERRIDE(RemainElectricCannonRoot, LargeCannonRoot)
public:
    explicit RemainElectricCannonRoot(const InitArg& arg);
    ~RemainElectricCannonRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    /// @returns whether the player is below the cannon and within the attack range.
    bool isPlayerInAttackRange() override;
    /// @returns the maximum distance at which the player is searched for. While the electric
    /// relic battle is active the regular search distance is used, otherwise the loiter distance.
    f32 getSearchMaxDist() override;

protected:
    void calc_() override;

    // static_param at offset 0x60
    const float* mSearchMaxDistLoiter_s{};
};
KSYS_CHECK_SIZE_NX150(RemainElectricCannonRoot, 0x68);

}  // namespace uking::ai
