#pragma once

#include <math/seadVector.h>
#include "Game/Actor/Action/actionActionEx.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/System/VFRValue.h"

namespace uking::action {

class LargeDamage : public ActionEx {
    SEAD_RTTI_OVERRIDE(LargeDamage, ActionEx)
public:
    explicit LargeDamage(const InitArg& arg);
    ~LargeDamage() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool isChangeable() const override;

protected:
    void calc_() override;

    // static_param at offset 0x20
    const int* mActionTime_s{};

    /// Time left in the large damage reaction.
    ksys::Timer mTimer{};  // 0x28
    /// Movement speed factor, damped while the damage reaction plays.
    ksys::VFRValue mSpeedVFR;  // 0x34
    /// Direction the damage came from; also used as the character controller's front direction.
    sead::Vector3f mImpactDir{};  // 0x40
    /// 0: playing the large damage animation, 1: getting up.
    s32 mState{};  // 0x4c
    /// Only zero-initialised by the constructor; never read by any decompiled function, so its
    /// purpose is unknown. Kept to preserve the class size.
    u8 _50 = 0;  // 0x50
};
KSYS_CHECK_SIZE_NX150(LargeDamage, 0x58);

}  // namespace uking::action
