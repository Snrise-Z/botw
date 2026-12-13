#pragma once

#include "Game/Actor/Action/actionLinearFlyAttack.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/VFRValue.h"

namespace uking::action {

class SpinFlyAttack : public LinearFlyAttack {
    SEAD_RTTI_OVERRIDE(SpinFlyAttack, LinearFlyAttack)
public:
    explicit SpinFlyAttack(const InitArg& arg);
    ~SpinFlyAttack() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Returns the direction the attack points its target upwards towards.
    virtual void getTargetUpDir(sead::Vector3f* out) const;
    /// Returns how fast the attack spins around its up axis.
    virtual f32 getUpRotateSpeed() const;

    // static_param at offset 0xd8
    const float* mRotSpeed_s{};
    // 0xe0: the spin speed that is smoothed towards `mRotSpeed_s`
    ksys::VFRValue mRotSpeedVFR;
};
KSYS_CHECK_SIZE_NX150(SpinFlyAttack, 0xf0);

}  // namespace uking::action
