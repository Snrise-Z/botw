#pragma once

#include "Game/Actor/Action/actionBlownOff.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::act {
class DamageManagerBase;
}

namespace uking::action {

class PriestBossBlownOff : public BlownOff {
    SEAD_RTTI_OVERRIDE(PriestBossBlownOff, BlownOff)
public:
    explicit PriestBossBlownOff(const InitArg& arg);
    ~PriestBossBlownOff() override;

    /// Returns the reaction type to use for the blow off reaction of @a damage_mgr.
    virtual s32 getBlowOffDamageKind(uking::act::DamageManagerBase* damage_mgr);

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
};

}  // namespace uking::action
