#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

/// Plays the cog wheel's left or right animation when the gear manager changed the direction the
/// cog wheel rotates in.
class DgnObj_DLC_CogWheel_ASPlay : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(DgnObj_DLC_CogWheel_ASPlay, ksys::act::ai::Action)
public:
    explicit DgnObj_DLC_CogWheel_ASPlay(const InitArg& arg);
    ~DgnObj_DLC_CogWheel_ASPlay() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    /// Plays the cog wheel's clockwise or counterclockwise animation. The original code calls this
    /// through the vtable, so it is virtual (it occupies the class's own vtable slot after calc_).
    virtual void playGearDirectionAS();

    /// Whether the direction animation still has to be played; set when the action is entered and
    /// cleared once the animation has been played.
    /* 0x1c */ bool mShouldPlayDirectionAS = false;
};
KSYS_CHECK_SIZE_NX150(DgnObj_DLC_CogWheel_ASPlay, 0x20);

}  // namespace uking::action
