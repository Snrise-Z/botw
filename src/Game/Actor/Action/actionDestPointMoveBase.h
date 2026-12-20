#pragma once

#include <math/seadVector.h>

#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

/// Base class for the actions that move an actor towards a destination point. The direction and
/// the distance to the destination are kept in #mMoveDir, which subclasses fill in through
/// updateMoveDir().
class DestPointMoveBase : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(DestPointMoveBase, ksys::act::ai::Action)
public:
    explicit DestPointMoveBase(const InitArg& arg);
    ~DestPointMoveBase() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    /// Updates #mMoveDir with the vector from the actor to its destination point; empty in the
    /// base class. The original code calls this through the vtable, so it is virtual (it occupies
    /// the class's own vtable slot after calc_).
    virtual void updateMoveDir();

    /// Vector from the actor to its destination point.
    /* 0x1c */ sead::Vector3f mMoveDir = sead::Vector3f::zero;
    // static_param at offset 0x28
    const float* mSpeed_s{};
    // dynamic_param at offset 0x30
    int* mASSlot_d{};
    // dynamic_param at offset 0x38
    int* mSequenceBank_d{};
    // dynamic_param at offset 0x40
    bool* mIsIgnoreSame_d{};
    // dynamic_param at offset 0x48
    sead::SafeString mASName_d{};
};
KSYS_CHECK_SIZE_NX150(DestPointMoveBase, 0x58);

}  // namespace uking::action
