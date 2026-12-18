#pragma once

#include <math/seadVector.h>

#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class RotatedWait : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(RotatedWait, ksys::act::ai::Action)
public:
    explicit RotatedWait(const InitArg& arg);
    ~RotatedWait() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // map_unit_param at offset 0x20
    const int* mRotAxis_m{};
    // map_unit_param at offset 0x28
    const float* mTiltAngle_m{};
    /// Only zero-initialised by the constructor; no code in the binary reads or writes it, so its
    /// purpose is unknown. Kept so that the offsets of the following members are unchanged.
    /* 0x30 */ u8 _30[8]{};
    /// The axis the actor is tilted around; picked from mRotAxis_m when the action is entered.
    /* 0x38 */ sead::Vector3f mRotateAxis = sead::Vector3f::ey;
    /// Only initialised to zero by the constructor; no code in the binary reads or writes it, so
    /// its purpose is unknown. Kept so that the offsets of the following members are unchanged.
    /* 0x44 */ sead::Vector3f _44 = sead::Vector3f::zero;
    /// Only initialised to zero by the constructor; no code in the binary reads or writes it, so
    /// its purpose is unknown. Kept to preserve the class size.
    /* 0x50 */ sead::Vector3f _50 = sead::Vector3f::zero;
};
KSYS_CHECK_SIZE_NX150(RotatedWait, 0x60);

}  // namespace uking::action
