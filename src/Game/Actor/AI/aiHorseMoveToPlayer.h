#pragma once

#include <prim/seadBitFlag.h>
#include <prim/seadEnum.h>
#include "Game/Actor/AI/aiHorseFollow.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class HorseMoveToPlayer : public HorseFollow {
    SEAD_RTTI_OVERRIDE(HorseMoveToPlayer, HorseFollow)
public:
    explicit HorseMoveToPlayer(const InitArg& arg);
    ~HorseMoveToPlayer() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calcFollowPos(sead::Vector3f* out, const sead::Vector3f& self_pos,
                       const sead::Vector3f& target_pos, const sead::Vector3f& target_velocity,
                       const sead::Vector3f& self_dir) override;
    bool shouldStopOnChildEnd() override;
    bool shouldPassTargetPos() override;

    // static_param at offset 0xe0
    const float* mDistanceSuccessEndIfInterrupted_s{};
    // static_param at offset 0xe8
    const float* mDistanceResetGearInput_s{};

private:
    SEAD_ENUM(FollowFlag, RequestedExtraNavMesh, PreserveInitialPath, PathUpdatePending,
              WasPathUpdatePending)
    sead::BitFlag8 mFollowFlags;
};
KSYS_CHECK_SIZE_NX150(HorseMoveToPlayer, 0xf8);

}  // namespace uking::ai
