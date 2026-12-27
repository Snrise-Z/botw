#pragma once

#include "Game/Actor/Damage/actDamageStatus.h"
#include "Game/Actor/System/actMessageReceiverDamageField.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// Damage status for enemies that have status damage parameters. Water, grudge and weather
/// damage have independent timers, but all changes are reported to the owner's damage manager.
class EnemyDamageStatus : public DamageStatus {
    SEAD_RTTI_OVERRIDE(EnemyDamageStatus, DamageStatus)
public:
    explicit EnemyDamageStatus(ksys::act::Actor* owner) : DamageStatus(owner) {
        mReceiver.mValue = 2;
    }

    void reset() override;
    bool init(sead::Heap* heap) override;
    void updateFromActor() override;
    bool receiveMessage(const ksys::Message& message) override;
    void updateStatus() override;
    void setChemicalImmune(bool immune) override;
    void startStatus(s32 status) override;
    void endStatus(s32 status) override;

private:
    enum Status : s32 {
        HeavySnow = 1,
        Fire = 2,
        Freeze = 3,
        Electric = 4,
        ColdWater = 8,
        HotWater = 9,
        Lava = 10,
        Curse = 11,
    };

    void updateWaterEnvironmentStatus();
    void updateGrudgeContactStatus();
    void updateWeatherStatus();
    void updateWaterEnvironmentStatusTimer();
    void updateGrudgeStatusTimer();
    void updateWeatherStatusTimer();
    void applyElectricStatusFromChemical();
    void startLavaStatus();
    bool isTouchingGrudge() const;

    bool canStartFire() const;
    bool canStartFreeze() const;
    bool canStartElectric() const;
    bool canStartColdWater() const;
    bool canStartHotWater() const;
    bool canStartHeavySnow() const;
    void applyFireStatus();
    void applyFreezeStatus();
    void startColdWaterStatus();
    void startHotWaterStatus();
    void startHeavySnowStatus();
    void startCurseStatus();
    bool isInDeepLava(ksys::act::Actor* owner) const;
    void requestDeepLavaDamage();

    /* 0x1c */ f32 mWaterTimer{};
    /* 0x20 */ f32 mHeavySnowTimer{};
    /* 0x24 */ f32 mCurseDamageTimer{};
    /* 0x28 */ f32 mGrudgeContactTimer{};
    /* 0x30 */ MessageReceiverDamageField mReceiver;
    /* 0x68 */ bool mIgnoreColdWeather{};
};
KSYS_CHECK_SIZE_NX150(EnemyDamageStatus, 0x70);

}  // namespace uking::act
