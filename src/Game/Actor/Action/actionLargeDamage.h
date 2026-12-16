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
    // 0x28: time left in the large damage reaction
    ksys::Timer mTimer{};
    // 0x34: movement speed factor, damped while the damage reaction plays
    ksys::VFRValue mSpeedVFR;
    // 0x40: direction the damage came from
    sead::Vector3f mImpactDir{};
    // 0x4c: 0 = playing the damage animation, 1 = getting up
    s32 mState{};
    // 0x50: zero-initialised by the constructor, never read by any decompiled function
    u8 _50 = 0;
};
KSYS_CHECK_SIZE_NX150(LargeDamage, 0x58);

}  // namespace uking::action
