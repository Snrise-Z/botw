#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actBoneHandle.h"
#include "KingSystem/World/worldWindCapsule.h"

namespace uking::action {

class WindControl : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(WindControl, ksys::act::ai::Action)
public:
    explicit WindControl(const InitArg& arg);
    ~WindControl() override = default;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool hasUpdateForPreDeleteCb() override;
    bool updateForPreDelete() override;

protected:
    void calc_() override;

    /// Clamps the requested wind length to the maximum allowed by this action.
    virtual f32 limitWindLength(f32 length) const;

    // 0x20
    ksys::act::BoneHandle mBoneHandle;
    // static_param at offset 0xc8
    const float* mRadius_s{};
    // static_param at offset 0xd0
    const float* mMaxSpeed_s{};
    // static_param at offset 0xd8
    const float* mMaxRadSpeed_s{};
    // static_param at offset 0xe0
    const float* mRadAccel_s{};
    // static_param at offset 0xe8
    const float* mTemperature_s{};
    // static_param at offset 0xf0
    const bool* mUseEnvTemperature_s{};
    // static_param at offset 0xf8
    const bool* mIsModelControlOnly_s{};
    // static_param at offset 0x100
    sead::SafeString mTargetNodeName_s{};
    // 0x110
    f32 mRadSpeed{};
    // 0x118
    ksys::world::WindCapsule mWindCapsule;
    // 0x1a0: distance probed by the wind capsule's ray cast.
    f32 mProbedDistance{0.1f};
    // 0x1a4: the wind capsule's current length.
    f32 mWindLength{1.0f};
};
KSYS_CHECK_SIZE_NX150(WindControl, 0x1a8);

}  // namespace uking::action
