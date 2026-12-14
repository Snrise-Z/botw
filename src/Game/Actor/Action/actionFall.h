#pragma once

#include "Game/Actor/Action/actionActionEx.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/VFRValue.h"

namespace uking::action {

class Fall : public ActionEx {
    SEAD_RTTI_OVERRIDE(Fall, ActionEx)
public:
    explicit Fall(const InitArg& arg);
    ~Fall() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool isChangeable() const override;
    bool isFinished() const override;

protected:
    void calc_() override;

    // static_param at offset 0x20
    const float* mInWaterDepth_s{};
    // static_param at offset 0x28
    sead::SafeString mASName_s{};
    // 0x38
    ksys::VFRValue mSpeed;
    // 0x44
    ksys::VFRVec3f mAngularVelocity;
    // 0x68
    sead::Vector3f mFrontDir{};
};

}  // namespace uking::action
