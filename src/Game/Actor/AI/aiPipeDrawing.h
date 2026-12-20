#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

/// AI of a weapon that rings while the action requested through Weapon::mAction is 1: it waits in
/// its "待機" (standby) child and switches to its "鳴らす" (ring) child while that action is set.
class PipeDrawing : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(PipeDrawing, ksys::act::ai::Ai)
public:
    explicit PipeDrawing(const InitArg& arg);
    ~PipeDrawing() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

private:
    /// Switches to the "待機" (standby) child, passing it the bind node name and the equip
    /// offsets of the weapon, or "Root" and zero offsets if the actor is not a weapon.
    void changeToStandby();

    /// Switches to the "鳴らす" (ring) child, passing it the same parameters as changeToStandby.
    void changeToRingChild();
};
KSYS_CHECK_SIZE_NX150(PipeDrawing, 0x38);

}  // namespace uking::ai
