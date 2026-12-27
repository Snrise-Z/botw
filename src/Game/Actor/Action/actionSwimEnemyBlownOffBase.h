#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class SwimEnemyBlownOffBase : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(SwimEnemyBlownOffBase, ksys::act::ai::Action)
public:
    explicit SwimEnemyBlownOffBase(const InitArg& arg);
    ~SwimEnemyBlownOffBase() override;

    bool init_(sead::Heap* heap) override;
    bool isFinished() const override {
        if (mSkipFirstCalc)
            return false;
        return isSinkingBelowFloatDepth() || isActorOnGround();
    }
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    virtual void getBlownOffDir(sead::Vector3f& dir) const;
    virtual void updateBlownOffMotion();

    // static_param at offset 0x20
    const float* mSpeed_s{};
    // static_param at offset 0x28
    const float* mBlownHeight_s{};
    // static_param at offset 0x30
    const float* mPosReduceRatio_s{};
    // static_param at offset 0x38
    const float* mRotReduceRatio_s{};
    // static_param at offset 0x40
    const float* mInWaterDepth_s{};
    // static_param at offset 0x48
    const float* mFloatDepth_s{};
    // static_param at offset 0x50
    const bool* mUseKnockbackDir_s{};
    // static_param at offset 0x58
    sead::SafeString mAS_s{};

    // 0x68
    bool mSkipFirstCalc = true;

private:
    bool isSinkingBelowFloatDepth() const;
    bool isActorOnGround() const;
};
KSYS_CHECK_SIZE_NX150(SwimEnemyBlownOffBase, 0x70);

}  // namespace uking::action
