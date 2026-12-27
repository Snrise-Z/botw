#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/World/worldFirePillar.h"

namespace uking::action {

class ExpandSensor : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(ExpandSensor, ksys::act::ai::Action)
public:
    explicit ExpandSensor(const InitArg& arg);
    ~ExpandSensor() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

private:
    void sensorOn();
    void sensorOff();

    // static_param at offset 0x20
    const int* mAtkAttrType_s{};
    // static_param at offset 0x28
    const int* mAtkType_s{};
    // static_param at offset 0x30
    const float* mOffLength_s{};
    // static_param at offset 0x38
    const float* mOnLength_s{};

    /* 0x40 */ ksys::world::FirePillar mPillar;
    /* 0xb0 */ sead::Vector3f mVertexA = sead::Vector3f::zero;
    /* 0xbc */ sead::Vector3f mVertexB = sead::Vector3f::zero;
    /* 0xc8 */ sead::Vector3f mLocalHeightOffset = sead::Vector3f::zero;
    /* 0xd4 */ f32 mOriginalHeight = 1.0f;
    /* 0xd8 */ bool mSensorOn{};
};
KSYS_CHECK_SIZE_NX150(ExpandSensor, 0xe0);

}  // namespace uking::action
