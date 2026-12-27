#pragma once

#include "KingSystem/System/VFRValue.h"
#include "KingSystem/Utils/Types.h"
#include "KingSystem/World/worldDefines.h"
#include "KingSystem/World/worldJob.h"

namespace ksys::world {
class TempMgr : public Job {
    SEAD_RTTI_OVERRIDE(TempMgr, Job)
public:
    TempMgr();
    ~TempMgr() override;

    void reset();
    void setInstantTemperature();

    /// Resets the fog correction and starts the moisture-change timer.
    void x();

    f32 getTemperature() const { return mTemperature; }
    f32 getTempExtreme() const { return mTempExtreme; }
    float calcTemperature();

protected:
    JobType getType() const override { return JobType::Temp; }
    void calcType1_() override;
    void calcType2_() override;
    void calc_() override;
    void init_(sead::Heap* heap) override;

    void m8_null();

    float getStepValue() const;
    static float calcRandomMoisture();

private:
    float mTemperature2;
    VFRValue mVFRTemperature;
    float mWeatherOffset;
    float mPlayerElevation;
    float mHumidity;
    float mTemperature;
    /// Temperature the HUD displays; mirrors the value set by the player.
    float mTemperatureForUI;
    /// Body temperature reported by the player; source of `mTemperatureForUI`.
    float mPlayerTemperature;
    /// Second VFR value; never read or written by any decompiled function.
    VFRValue mVFRTemperatureForUI;
    float mStepValue;
    float mTempMax;
    float mTempMin;
    float mTempExtreme;
    s32 mSpeedupTimer;
    int mCurrentHour;
    Climate mCurrentClimate;
    float mMoisture;
    /// How long the current weather should keep adding moisture.
    float mWeatherMoistureTimer;
    /// Moisture contributed by the current weather influence.
    float mWeatherMoisture;
    /// Countdown that enables faster moisture changes while it is running.
    int mMoistureTimer;
    /// Amount the fog is reduced by when the `FogMinusCorrection` parameter is set.
    float mFogMinusCorrection;
    float mBloomThreshold;
    float mBloomIntensity;
};
KSYS_CHECK_SIZE_NX150(TempMgr, 0x90);

}  // namespace ksys::world
