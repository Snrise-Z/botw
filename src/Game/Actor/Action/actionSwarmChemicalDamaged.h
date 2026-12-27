#pragma once

#include "Game/Actor/Action/actionSwarmDamaged.h"
#include "Game/Actor/actActorTimer.h"

namespace uking::action {

class SwarmChemicalDamaged : public SwarmDamaged {
    SEAD_RTTI_OVERRIDE(SwarmChemicalDamaged, SwarmDamaged)
public:
    explicit SwarmChemicalDamaged(const InitArg& arg);
    ~SwarmChemicalDamaged() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    void createSwarmDropActors(act::Swarm* swarm) override;
    void calcDropSpawnPosAndDir(act::DamageManagerBase* damage_mgr, sead::Vector3f* pos,
                                sead::Vector3f* dir) override;

private:
    void initDamageState();
    void clearChemicalStatusDamage();
    void getDropPosition(sead::Vector3f* pos, act::DamageManagerBase* damage_mgr, s32 slot) const;

    /* 0x1c0 */ const float* mResetChemicalTimer_s{};
    /* 0x1c8 */ const bool* mIsResetAllObject_s{};
    /* 0x1d0 */ bool mPendingChemicalReset{};
    /* 0x1d4 */ s32 mElementState = -1;
    /* 0x1d8 */ s32 mCollisionSlot = -1;
    /* 0x1e0 */ ActorTimer mResetTimer;
};
KSYS_CHECK_SIZE_NX150(SwarmChemicalDamaged, 0x1f8);

}  // namespace uking::action
