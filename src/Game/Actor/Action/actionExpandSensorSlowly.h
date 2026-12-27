#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/World/worldFirePillar.h"

namespace ksys::phys {
class CapsuleRigidBody;
}

namespace uking::action {

class ExpandSensorSlowly : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(ExpandSensorSlowly, ksys::act::ai::Action)
public:
    explicit ExpandSensorSlowly(const InitArg& arg);
    ~ExpandSensorSlowly() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

private:
    void sensorOn();
    void sensorOff();
    void updateSensorScale(ksys::phys::CapsuleRigidBody* capsule);

    // static_param at offset 0x20
    const int* mAtkAttrType_s{};
    // static_param at offset 0x28
    const int* mAtkType_s{};
    // static_param at offset 0x30
    const float* mOffLength_s{};
    // static_param at offset 0x38
    const float* mOnLength_s{};
    // static_param at offset 0x40
    const float* mAtExpandStep_s{};

    /* 0x48 */ ksys::world::FirePillar mPillar;
    /* 0xb8 */ sead::Vector3f mVertexA = sead::Vector3f::zero;
    /* 0xc4 */ sead::Vector3f mVertexB = sead::Vector3f::zero;
    /* 0xd0 */ sead::Vector3f mLocalHeightOffset = sead::Vector3f::zero;
    /* 0xdc */ f32 mOriginalHeight = 1.0f;
    /* 0xe0 */ f32 mTargetScale = 1.0f;
    /* 0xe4 */ f32 mCurrentScale = 1.0f;
    /* 0xe8 */ bool mSensorOn{};
    /* 0xe9 */ bool mShowScale{};
};
KSYS_CHECK_SIZE_NX150(ExpandSensorSlowly, 0xf0);

}  // namespace uking::action
