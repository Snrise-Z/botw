#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/Effect/eftXLinkEffect.h"

namespace uking::ai {

class DragonReturn : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(DragonReturn, ksys::act::ai::Ai)
public:
    explicit DragonReturn(const InitArg& arg);
    ~DragonReturn() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    void changeToMoveChild();

    // static_param at offset 0x38
    const float* mSpeed_s{};
    // static_param at offset 0x40
    const float* mRotateRate_s{};
    // static_param at offset 0x48
    const float* mChangeMoveHeight_s{};
    // static_param at offset 0x50
    const float* mFinishHeight_s{};
    // static_param at offset 0x58
    const float* mAngle_s{};
    // static_param at offset 0x60
    const float* mAvoidStartDistance_s{};
    // static_param at offset 0x68
    const float* mReturnStartFrame_s{};

    /* 0x70 */ bool mReturnDirectionSet{};
    /* 0x74 */ sead::Vector3f mReturnDirection = sead::Vector3f::ez;
    /* 0x80 */ f32 mSpeedBlend{};
    /* 0x84 */ f32 mInitialSpeed{};
    /* 0x88 */ sead::Vector3f mAvoidanceDirection = sead::Vector3f::ex;
    /* 0x94 */ f32 mAvoidanceWeight{};
    /* 0x98 */ f32 mAvoidDistance = -1.0f;
    /* 0x9c */ bool mCloudEmitted{};
    /* 0xa0 */ eft::Effect mCloudEffect;
};
KSYS_CHECK_SIZE_NX150(DragonReturn, 0xc0);

}  // namespace uking::ai
