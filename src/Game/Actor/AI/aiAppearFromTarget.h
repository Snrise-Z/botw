#pragma once

#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class AppearFromTarget : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(AppearFromTarget, ksys::act::ai::Ai)
public:
    explicit AppearFromTarget(const InitArg& arg);
    ~AppearFromTarget() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Writes the direction to face when appearing to @a out.
    virtual void getAppearDir(sead::Vector3f* out);
    /// Writes the base position to appear around to @a out.
    virtual void getAppearBasePos(sead::Vector3f* out);
    /// Returns whether @a pos is a valid position for the actor to appear at.
    virtual bool isValidAppearPos(const sead::Vector3f& pos);
    /// Places the actor at @a pos and shows it.
    virtual void appearAtPos(const sead::Vector3f& pos);

    // static_param at offset 0x38
    const float* mDist_s{};
    // static_param at offset 0x40
    const float* mTeraDist_s{};
    // map_unit_param at offset 0x48
    const int* mNearCreateAppearID_m{};
    // aitree_variable at offset 0x50
    bool* mIsStopFallCheck_a{};

    /// Countdown until the AI tries to find a position to appear at.
    /* 0x58 */ s32 mAppearDelay{};
    /// The actor's damage callback. TODO: model uking::act::AppearFromTargetDamageCallback.
    /* 0x60 */ u8 _60[0x28];
    /// Countdown until the actor appears once mNearCreateAppearID_m was resolved.
    /* 0x88 */ f32 mAppearWaitTimer{};
    /* 0x8c */ bool mIsAppearWaitTimerActive{};
    /* 0x8d */ bool _8d{};
    /* 0x8e */ bool _8e{};
};
KSYS_CHECK_SIZE_NX150(AppearFromTarget, 0x90);

}  // namespace uking::ai
