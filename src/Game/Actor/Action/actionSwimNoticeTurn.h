#pragma once

#include "Game/Actor/Action/actionWaterFloatBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/Timer.h"

namespace uking::action {

class SwimNoticeTurn : public WaterFloatBase {
    SEAD_RTTI_OVERRIDE(SwimNoticeTurn, WaterFloatBase)
public:
    explicit SwimNoticeTurn(const InitArg& arg);
    ~SwimNoticeTurn() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x60
    const float* mAngSpd_s{};
    // static_param at offset 0x68
    sead::SafeString mASName_s{};
    // dynamic_param at offset 0x78
    sead::Vector3f* mTargetPos_d{};
    // 0x80: only initialised by the constructor; no code in the game updates or reads it.
    ksys::Timer mTimer{0.0f, 0.0f, -1.0f};
};
KSYS_CHECK_SIZE_NX150(SwimNoticeTurn, 0x90);

/// Sets @a actor's angular velocity so that it turns to face @a action's target position within
/// @a duration seconds.
void setActorAngularVelocityToFacePoint(SwimNoticeTurn* action, ksys::act::Actor* actor,
                                        f32 duration);

}  // namespace uking::action
