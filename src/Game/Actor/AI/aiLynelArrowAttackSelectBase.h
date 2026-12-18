#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class LynelArrowAttackSelectBase : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(LynelArrowAttackSelectBase, ksys::act::ai::Ai)
public:
    explicit LynelArrowAttackSelectBase(const InitArg& arg);
    ~LynelArrowAttackSelectBase() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Returns whether the state of the enemy target calls for a normal (horizontal) shot.
    bool isNormalShootTargetState() const;

    /// Sets the "shoot upward" flag and switches to the "上空撃ち" (shoot upward) child.
    void changeToShootUpwardChild(ksys::act::ai::InlineParamPack* params = nullptr);

    /// Flag bit of the "LynelAIFlags" AI tree variable, set when the Lynel also shoots arrows
    /// upward in addition to the normal shot.
    static constexpr s32 cFlagShootUpward = 0x20;

    // aitree_variable at offset 0x38
    int* mLynelAIFlags_a{};
};

}  // namespace uking::ai
