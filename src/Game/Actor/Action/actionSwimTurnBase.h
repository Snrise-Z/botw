#pragma once

#include "Game/Actor/Action/actionSwimRotateBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/VFRValue.h"

namespace uking::action {

class SwimTurnBase : public SwimRotateBase {
    SEAD_RTTI_OVERRIDE(SwimTurnBase, SwimRotateBase)
public:
    explicit SwimTurnBase(const InitArg& arg);
    ~SwimTurnBase() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    /// Writes the position the actor should turn towards to @a pos, if @a pos is not null.
    void getTurnTargetPos(sead::Vector3f* pos) override;

protected:
    void calc_() override;

    // static_param at offset 0xa8
    const float* mFinRotate_s{};
    // dynamic_param at offset 0xb0
    sead::Vector3f* mTargetPos_d{};
    // 0xb8: never read or written. The class reserves these 0x24 bytes for members that no
    // function touches: the constructor only initialises the parameter pointers above and
    // mRotSpeedVFR below, and neither this class nor its subclass SwimTurn refers to the region.
    u8 _b8[0x24];
    // 0xdc
    /// Smoothed rotation speed, the same kind of value as SwimRotateBase's; the original only
    /// constructs it in this class, and no code reads or writes it.
    ksys::VFRValue mRotSpeedVFR;
};
KSYS_CHECK_SIZE_NX150(SwimTurnBase, 0xe8);

}  // namespace uking::action
