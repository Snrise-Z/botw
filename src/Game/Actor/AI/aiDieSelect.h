#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class DieSelect : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(DieSelect, ksys::act::ai::Ai)
public:
    explicit DieSelect(const InitArg& arg);
    ~DieSelect() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool isChangeable() const override;

    /// Chooses the child that plays the death animation matching the damage the actor took.
    /// @param reaction_type reaction type of the strongest attack received
    /// @param damage_type   damage type of the strongest attack received
    /// @param sp_hit        whether the strongest attack was a weak point (SP) hit
    /// @param silent_kill   whether the strongest attack was a silent kill
    virtual void changeToDieState(s32 reaction_type, s32 damage_type, bool sp_hit,
                                  bool silent_kill);

    /// Lets subclasses adjust the actor before it is deleted (e.g. to drop an item).
    virtual void prepareDrop();

    /// Returns whether the damage was a water hit (reaction 0x16 and damage type 0x1d), which
    /// makes the actor play the "濡死" (drown death) child.
    bool isDrownDamage(s32 reaction_type, s32 damage_type) const;

protected:
    void calc_() override;
};

}  // namespace uking::ai
