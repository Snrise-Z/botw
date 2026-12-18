#pragma once

#include "Game/Actor/AI/aiWithoutWeaponArrow.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class SiteBossGaleArrowRoot : public WithoutWeaponArrow {
    SEAD_RTTI_OVERRIDE(SiteBossGaleArrowRoot, WithoutWeaponArrow)
public:
    explicit SiteBossGaleArrowRoot(const InitArg& arg);
    ~SiteBossGaleArrowRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Sets @a hit_child_device when one of the recorded hits is on the Gale bow's child device.
    /// @a hit_player is part of the base signature and is left untouched by this override.
    bool checkAttackInfoHits(bool* hit_child_device, bool* hit_player) override;
};

}  // namespace uking::ai
