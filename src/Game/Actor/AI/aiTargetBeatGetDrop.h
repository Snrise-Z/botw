#pragma once

#include "Game/Actor/AI/aiTargetBeatCheck.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::ai {

class TargetBeatGetDrop : public TargetBeatCheck {
    SEAD_RTTI_OVERRIDE(TargetBeatGetDrop, TargetBeatCheck)
public:
    explicit TargetBeatGetDrop(const InitArg& arg);
    ~TargetBeatGetDrop() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    bool isChangeable() const override;

protected:
    void calc_() override;

private:
    /// Searches the actor's awareness sources for the nearest dropped actor that can be picked up
    /// and stores it in #mDroppedTargetLink.
    /// @return whether such a target was found.
    bool findNearestDroppedTarget();
    /// Moves #mDroppedTargetLink to #mTargetBaitLink and switches to the pick-up child.
    void changeToPickUpDropChild();

    // static_param at offset 0x38
    const float* mSearchDist_s{};
    /// Link to the dropped actor handed to the pick-up child as "TargetBait".
    /* 0x40 */ ksys::act::BaseProcLink mTargetBaitLink;
    /// Link to the dropped actor found by #findNearestDroppedTarget.
    /* 0x50 */ ksys::act::BaseProcLink mDroppedTargetLink;
    /* 0x60 */ sead::Vector3f mTargetPos;
    /// Whether an aware player actor is currently near the actor.
    /* 0x6c */ bool mHasAwarePlayerInNearRange{};
};
KSYS_CHECK_SIZE_NX150(TargetBeatGetDrop, 0x70);

}  // namespace uking::ai
