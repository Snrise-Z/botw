#pragma once

#include "Game/Actor/AI/aiWaterSurface.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class WaterSurface4RemainsLava : public WaterSurface {
    SEAD_RTTI_OVERRIDE(WaterSurface4RemainsLava, WaterSurface)
public:
    explicit WaterSurface4RemainsLava(const InitArg& arg);
    ~WaterSurface4RemainsLava() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    void initWaterLevelState() override;
    void updateWaterLevelState() override;

protected:
    void calc_() override;

    enum class State : s32 {
        /// The water level has not been changed yet.
        Idle = 0,
        /// The child that raises the water level is running.
        Rising = 1,
        /// The water level has been raised and the AI is waiting for the signal again.
        Raised = 2,
        /// The child that restores the water level is running.
        Restoring = 3,
    };

    /// The stage of the water level change sequence.
    /* 0xa4 */ State mState = State::Idle;
    /// Whether the placement link signal was on the previous time the state was updated.
    /* 0xa8 */ bool mWasSignalOn = false;
};
KSYS_CHECK_SIZE_NX150(WaterSurface4RemainsLava, 0xb0);

}  // namespace uking::ai
