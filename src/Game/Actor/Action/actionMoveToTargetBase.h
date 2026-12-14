#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class MoveToTargetBase : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(MoveToTargetBase, ksys::act::ai::Action)
public:
    explicit MoveToTargetBase(const InitArg& arg);
    ~MoveToTargetBase() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Advances @p pos towards @p target by (getMoveSpeed() * frame delta). Returns whether the
    /// target was reached.
    virtual bool advancePosTowardTarget(sead::Vector3f& pos, const sead::Vector3f& target);
    virtual f32 getMoveSpeed() = 0;

    // dynamic_param at offset 0x20
    sead::Vector3f* mDynTargetPos_d{};
    // dynamic_param at offset 0x28
    sead::Vector3f* mDynStartPos_d{};
    // 0x30
    sead::Vector3f mCurrentPos = sead::Vector3f::zero;
};
KSYS_CHECK_SIZE_NX150(MoveToTargetBase, 0x40);

}  // namespace uking::action
