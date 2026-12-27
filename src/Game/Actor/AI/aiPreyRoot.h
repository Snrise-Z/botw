#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class PreyRoot : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(PreyRoot, ksys::act::ai::Ai)
public:
    explicit PreyRoot(const InitArg& arg);
    ~PreyRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    /// @return whether any of @a flags is set in the root AI's state flags.
    bool testStateFlags(u32 flags) const;
    /// Sets or clears @a flags in the root AI's state flags.
    void setStateFlags(u32 flags, bool enable);

protected:
    void calc_() override;

    virtual bool isInDeepWater() const;
    virtual bool shouldChangeToInWaterAction();
    virtual bool shouldChangeToRiding();
    virtual bool shouldChangeToFall();
    virtual bool isFallStateEndedMaybe();
    virtual bool shouldChangeToReaction();
    virtual void updateGrabAttClient();
    virtual void updateStateTransition();
    virtual void changeToNormalOnStateEnd();
    virtual void onChildFinished();
    virtual void changeToInitialState();
    virtual void changeToReaction();
    virtual void changeToFall();
    virtual void changeToNormalAction();

    void resetFallState();
    void fadeoutDelete();
    bool isInWaterMaybe() const;

    // static_param at offset 0x38
    const int* mAfterEscapeForceEndState_s{};
    // static_param at offset 0x40
    const float* mInWaterDepth_s{};
    // static_param at offset 0x48
    const float* mEscapeForceEndTime_s{};
    // static_param at offset 0x50
    const bool* mIsCheckFreeFall_s{};
    // static_param at offset 0x58
    const bool* mIsCheckStuckConsiderY_s{};
    // static_param at offset 0x60
    const bool* mIsUseWeakForcePushOutside_s{};
    // static_param at offset 0x68
    const bool* mIsEnableEscapeForceEndCheck_s{};
    // aitree_variable at offset 0x70
    int* mCreateDeadConditionType_a{};
    // aitree_variable at offset 0x78
    float* mFramesStuckOnTerrain_a{};
    // aitree_variable at offset 0x80
    bool* mIsStuckOnTerrain_a{};
    // aitree_variable at offset 0x88
    bool* mIsChangeableStateFreeFall_a{};
    // aitree_variable at offset 0x90
    bool* mIsUseTerritory_a{};

    // The remaining fields are not modelled yet.
    u8 _98[0x168];  // 0x98

    /// Initial airborne height minus current height: positive on a drop, negative on a rise.
    /* 0x200 */ f32 mFallDeltaY{};
    /* 0x204 */ bool mCanLift{};
    /* 0x205 */ bool mIsFalling{};
};
KSYS_CHECK_SIZE_NX150(PreyRoot, 0x208);

}  // namespace uking::ai
