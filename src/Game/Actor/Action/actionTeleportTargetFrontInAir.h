#pragma once

#include "Game/Actor/actActorPhysicsState.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/Timer.h"

namespace uking::action {

class TeleportTargetFrontInAir : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(TeleportTargetFrontInAir, ksys::act::ai::Action)
public:
    explicit TeleportTargetFrontInAir(const InitArg& arg);
    ~TeleportTargetFrontInAir() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    void faceEnemyTarget();

    enum class Phase {
        WarpToTarget,
        FindDestination,
        MoveToDestination,
        AdjustHeight,
        Stop,
        Failed,
    };

    // map_unit_param at offset 0x20
    const float* mTerritoryArea_m{};
    // static_param at offset 0x28
    const float* mDistMin_s{};
    // static_param at offset 0x30
    const float* mDistMax_s{};
    // static_param at offset 0x38
    const float* mFrontAngle_s{};
    // static_param at offset 0x40
    const float* mHeightOffset_s{};
    // static_param at offset 0x48
    const float* mTerritoryArea_s{};

    /* 0x50 */ act::ActorPhysicsState mPhysicsState;
    /* 0x5c */ Phase mPhase = Phase::WarpToTarget;
    /* 0x60 */ sead::Vector3f mTeleportPos{0.0f, 0.0f, 0.0f};
    /* 0x6c */ ksys::Timer mMoveTimer;
};
KSYS_CHECK_SIZE_NX150(TeleportTargetFrontInAir, 0x78);

}  // namespace uking::action
