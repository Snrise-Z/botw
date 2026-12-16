#pragma once

#include "Game/Actor/Action/actionActionEx.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actIDamageManager.h"

namespace uking::action {

class Thrown : public ActionEx {
    SEAD_RTTI_OVERRIDE(Thrown, ActionEx)
public:
    explicit Thrown(const InitArg& arg);
    ~Thrown() override = default;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x20
    const int* mReactionLevel_s{};
    // static_param at offset 0x28
    const bool* mIsForceOnly_s{};
    // static_param at offset 0x30
    const bool* mIsOnImpact_s{};
    // static_param at offset 0x38
    sead::SafeString mAS_s{};
    // static_param at offset 0x48
    sead::SafeString mThrownKey_s{};
    // static_param at offset 0x58
    const sead::Vector3f* mRotSpd_s{};
    // dynamic_param at offset 0x60
    float* mPower_d{};
    // dynamic_param at offset 0x68
    bool* mIsShootByPlayer_d{};
    // dynamic_param at offset 0x70
    sead::Vector3f* mTargetDir_d{};
    // 0x78: callback registered on the actor's damage manager while the actor is being thrown
    ksys::act::DamageCallback mDamageCallback;
    // 0xa0: reaction level the damage callback reports to the damage manager
    s32 mDamageReactionLevel{};
    // 0xa4: set by enter_ and cleared by the first calc_, which skips the throw update once
    bool mIsSkipThrowUpdate{};
    // 0xa5: set once the throw update is over and the actor starts falling freely
    bool mIsThrowUpdateDone{};
    // 0xa6: still-unnamed throw state
    u8 _a6[0x2];
    // 0xa8: still-unnamed linear and angular damping saved on enter and restored on leave
    u8 _a8[0x8];
};

}  // namespace uking::action
