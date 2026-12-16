#pragma once

#include "Game/Actor/AI/aiWaterSurfaceBase.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class WaterSurface : public WaterSurfaceBase {
    SEAD_RTTI_OVERRIDE(WaterSurface, WaterSurfaceBase)
public:
    explicit WaterSurface(const InitArg& arg);
    ~WaterSurface() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    /// Selects the water level child that matches the actor's current state when the AI is entered.
    virtual void initWaterLevelState();
    /// Keeps the water level child in sync with the actor's signals.
    virtual void updateWaterLevelState();

protected:
    void calc_() override;

    /// @returns whether the signal of the placement link that matches the link tag type is on.
    bool checkLinkTagSignal() const;

    /// Changes to the child that raises the water level.
    /// @returns whether the child was changed.
    bool changeToWaterLevelChange();
    /// Changes to the child that restores the water level.
    /// @returns whether the child was changed.
    bool changeToWaterLevelRestore();
    /// Changes to the "待機" (wait) child and stops the move sound.
    void changeToWait();

    // static_param at offset 0x78
    const int* mLinkTagType_s{};
    // map_unit_param at offset 0x80
    const float* mRiseLength_m{};
    // map_unit_param at offset 0x88
    const float* mRiseSpeed_m{};
    // 0x90 (unused: zero-initialised by the constructor; no function in the binary reads it)
    void* _90{};
    // 0x98 (unused: never read or written by any function in the binary)
    u8 _98[0xc];
};
KSYS_CHECK_SIZE_NX150(WaterSurface, 0xa8);

}  // namespace uking::ai
