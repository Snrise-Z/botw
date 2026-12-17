#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

class PredictVacuumShoot : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(PredictVacuumShoot, ksys::act::ai::Action)
public:
    explicit PredictVacuumShoot(const InitArg& arg);
    ~PredictVacuumShoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    virtual void applyPosReduceRatio();

    // static_param at offset 0x20
    const float* mPosReduceRatio_s{};
    // static_param at offset 0x28
    const float* mAngReduceRatio_s{};
    // static_param at offset 0x30
    const float* mRotSpd_s{};
    // static_param at offset 0x38
    const bool* mIsReuseBullet_s{};
    // static_param at offset 0x40
    sead::SafeString mASName_s{};
    // 0x50: fields that have not been decompiled yet.
    u8 _50[0x130 - 0x50];  // 0x50
};
KSYS_CHECK_SIZE_NX150(PredictVacuumShoot, 0x130);

}  // namespace uking::action
