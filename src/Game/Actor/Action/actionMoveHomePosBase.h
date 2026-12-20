#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace ksys::phys {
class RigidBody;
}

namespace uking::action {

class MoveHomePosBase : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(MoveHomePosBase, ksys::act::ai::Action)
public:
    explicit MoveHomePosBase(const InitArg& arg);
    ~MoveHomePosBase() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    virtual ksys::phys::RigidBody* getRigidBody() const;

protected:
    void calc_() override;

    // static_param at offset 0x20
    const bool* mIsReturn_s{};
    // dynamic_param at offset 0x28
    float* mDynMoveDis_d{};
    // dynamic_param at offset 0x30
    float* mDynMoveSpeed_d{};
    // 0x38: the local offset from the home position that the actor is moving from
    sead::Vector3f mCurrentPos = sead::Vector3f::zero;
    // 0x44: the local offset from the home position that the actor is moving towards
    sead::Vector3f mTargetPos = sead::Vector3f::zero;
};
KSYS_CHECK_SIZE_NX150(MoveHomePosBase, 0x50);

}  // namespace uking::action
