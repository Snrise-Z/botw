#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class EnemyFindShootable : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(EnemyFindShootable, ksys::act::ai::Ai)
public:
    explicit EnemyFindShootable(const InitArg& arg);

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

    /// Switches to the "アクション" child, passing the target actor and position.
    void changeToActionChild();

protected:
    /// Acquires the target and checks whether the actor can grab it.
    bool checkGrab();

    // static_param at offset 0x38
    const float* mGrabCheckRadius_s{};
    // static_param at offset 0x40
    const bool* mCanGrabHeavy_s{};
    // static_param at offset 0x48
    const sead::Vector3f* mAttOffset_s{};
    // dynamic_param at offset 0x50
    ksys::act::BaseProcLink* mTargetActor_d{};
    // static_param at offset 0x58
    const float* mChaseItemDist_s{};
    // static_param at offset 0x60
    const float* mChaseItemSpeed_s{};

    // Target actor's position, cached from the target's transform.
    sead::Vector3f mTargetPos;
    // Whether the target actor has a connected calc parent (from its previous frame's flags).
    bool mTargetHasCalcParent{};
};
KSYS_CHECK_SIZE_NX150(EnemyFindShootable, 0x78);

}  // namespace uking::ai
