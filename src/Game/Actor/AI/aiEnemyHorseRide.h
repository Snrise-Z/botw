#pragma once

#include "Game/Actor/Horse/AI/aiRideHorseNonPlayer.h"
#include "KingSystem/ActorSystem/actIDamageManager.h"

namespace uking::ai {

class EnemyHorseRide : public RideHorseNonPlayer {
    SEAD_RTTI_OVERRIDE(EnemyHorseRide, RideHorseNonPlayer)
public:
    explicit EnemyHorseRide(const InitArg& arg);
    ~EnemyHorseRide() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    bool handleMessage_(const ksys::Message& message) override;
    void clearHorseBind() override;

private:
    class MinDamageTypeCallback : public ksys::act::DamageCallback {
    public:
        void call(u32* damage, s32* impulse, u32* min_damage, u32* reaction_type, u32* damage_type,
                  u64 damage_info) override;
    };

    class RemapDamageTypeCallback : public ksys::act::DamageCallback {
    public:
        void call(u32* damage, s32* impulse, u32* min_damage, u32* reaction_type, u32* damage_type,
                  u64 damage_info) override;
    };

    class ForceDamageTypeCallback : public ksys::act::DamageCallback {
    public:
        void call(u32* damage, s32* impulse, u32* min_damage, u32* reaction_type, u32* damage_type,
                  u64 damage_info) override;
    };

    const int* mUpperBodyASSlot_s{};
    const int* mLowerBodyASSlot_s{};
    bool mRiderASBonesSet{};
    MinDamageTypeCallback mMinDamageType;
    RemapDamageTypeCallback mRemapDamageType;
    ForceDamageTypeCallback mForceDamageType;
};
KSYS_CHECK_SIZE_NX150(EnemyHorseRide, 0x170);

}  // namespace uking::ai
