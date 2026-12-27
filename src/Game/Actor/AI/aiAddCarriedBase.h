#pragma once

#include <math/seadMatrix.h>
#include "Game/Actor/actCarriedDataConstraint.h"
#include "KingSystem/ActorSystem/actActorBind.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class AddCarriedBase : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(AddCarriedBase, ksys::act::ai::Ai)
public:
    explicit AddCarriedBase(const InitArg& arg);
    ~AddCarriedBase() override;

    bool hasUpdateForPreDeleteCb() override;
    bool updateForPreDelete() override;
    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

    /// Returns whether the carried actor is too far away from its carrier.
    virtual bool isBeyondFailDistance() const;
    virtual ksys::act::ActorBind* getModelBindInfo() = 0;
    virtual void initModelBindInfo() = 0;
    virtual void setModelBindOffsetMtx(const sead::Matrix34f& mtx) = 0;

    /// Returns whether the AI waits until the carried actor reached its lift offset before it
    /// considers the actor as held.
    virtual bool shouldWaitForLiftOffset() const { return true; }

protected:
    // static_param at offset 0x38
    const float* mFailDistance_s{};
    // static_param at offset 0x40
    const bool* mIsRecoverCharCtrlAxis_s{};
    // static_param at offset 0x48
    const bool* mIsUseConstraint_s{};
    // static_param at offset 0x50
    sead::SafeString mHoldOnXLinkKey_s{};
    /* 0x60 */ u32 mCarriedState{};
    // 0x68
    uking::act::CarriedDataConstraint mConstraint;
};
KSYS_CHECK_SIZE_NX150(AddCarriedBase, 0xc0);

}  // namespace uking::ai
