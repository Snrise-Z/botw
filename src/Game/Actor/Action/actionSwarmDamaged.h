#pragma once

#include "Game/Actor/Action/actionSwarmDamagedBase.h"

namespace uking::act {
class DamageManagerBase;
}

namespace uking::action {

class SwarmDamaged : public SwarmDamagedBase {
    SEAD_RTTI_OVERRIDE(SwarmDamaged, SwarmDamagedBase)
public:
    explicit SwarmDamaged(const InitArg& arg);
    ~SwarmDamaged() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    virtual void createSwarmDropActors(act::Swarm* swarm);
    virtual void calcDropSpawnPosAndDir(act::DamageManagerBase* damage_mgr, sead::Vector3f* pos,
                                        sead::Vector3f* dir);

    // static_param at offset 0x1b8
    const int* mDeadSubActorMax_s{};
};
KSYS_CHECK_SIZE_NX150(SwarmDamaged, 0x1c0);

}  // namespace uking::action
