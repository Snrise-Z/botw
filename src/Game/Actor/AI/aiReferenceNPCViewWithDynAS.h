#pragma once

#include <prim/seadSafeString.h>

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::ai {

class ReferenceNPCViewWithDynAS : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(ReferenceNPCViewWithDynAS, ksys::act::ai::Ai)
public:
    explicit ReferenceNPCViewWithDynAS(const InitArg& arg);
    ~ReferenceNPCViewWithDynAS() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool isFailed() const override;
    bool isFinished() const override;

protected:
    void calc_() override;

    /// Writes the position of the NPC this AI is linked to to `pos`.
    bool getLinkedNpcPos(sead::Vector3f* pos);
    /// Returns whether `pos` is within the view angle defined by TurnStartAngle.
    bool isPosInViewAngle(const sead::Vector3f& pos);
    /// Changes to the "回転" (spin) child, making it look at `pos`.
    void changeToSpin(const sead::Vector3f& pos);

    // static_param at offset 0x38
    const float* mTurnStartAngle_s{};
    // static_param at offset 0x40
    const bool* mCheckOnce_s{};
    // dynamic_param at offset 0x48
    sead::SafeString mDynASKey_d{};
    // Link to the NPC this AI references
    /* 0x58 */ ksys::act::BaseProcLink mLinkedNpc;
};
KSYS_CHECK_SIZE_NX150(ReferenceNPCViewWithDynAS, 0x68);

}  // namespace uking::ai
