#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>

#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/VFRValue.h"

namespace xlink2 {
class HandleSLink;
}

namespace uking::action {

class GearRotate : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(GearRotate, ksys::act::ai::Action)
public:
    explicit GearRotate(const InitArg& arg);
    ~GearRotate() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    bool handleMessage_(const ksys::Message& message) override;

    // static_param at offset 0x20
    const float* mStopCheckSpdRate_s{};
    // static_param at offset 0x28
    const float* mCheckSpdIdlingRate_s{};
    // static_param at offset 0x30
    const bool* mIsReverse_s{};
    // static_param at offset 0x38
    const bool* mIsTwoWayGear_s{};
    // map_unit_param at offset 0x40
    const int* mDgnRotDir_m{};
    // map_unit_param at offset 0x48
    const float* mRotateSpeed_m{};

    // 0x50: the actor's rotation base from the previous frame, used to check whether the gear
    // is still rotating.
    sead::Vector3f mPrevBaseVec = sead::Vector3f::zero;
    // 0x5c: rotation threshold (radians) for the stop check.
    f32 mStopCheckAngle{};
    // 0x60: the gear's time-scaled rotation speed.
    ksys::VFRValue mAngularSpeed;
    // 0x6c: the target rotation speed, with the direction and reverse flags applied.
    f32 mRotateSpeed{};
    // 0x70: the playing "Roll" sound event.
    xlink2::HandleSLink* mHandle{};
};
KSYS_CHECK_SIZE_NX150(GearRotate, 0x78);

}  // namespace uking::action
