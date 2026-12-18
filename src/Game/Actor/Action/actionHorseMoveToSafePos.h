#pragma once

#include "Game/Actor/Horse/Action/actionAnimalMoveGuidedBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/Physics/NavMesh/physNavMeshGoalQuery.h"

namespace ksys::phys {
class NavMeshCharacter;
}

namespace uking::action {

class HorseMoveToSafePos;

class HorseMoveToSafePos : public AnimalMoveGuidedBase {
    SEAD_RTTI_OVERRIDE(HorseMoveToSafePos, AnimalMoveGuidedBase)
public:
    explicit HorseMoveToSafePos(const InitArg& arg);
    ~HorseMoveToSafePos() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x78
    const float* mSearchRadius_s{};
    // static_param at offset 0x80
    const float* mAreaThreshold_s{};
    // static_param at offset 0x88
    const float* mResolvePenetrationRadiusScale_s{};
    // static_param at offset 0x90
    const float* mResolvePenetrationSearchRadius_s{};
    // static_param at offset 0x98
    const bool* mSetEndIfCurrentFaceIsSafe_s{};

    // 0xa0: the goal-position query that is submitted after the safe-position query succeeds.
    ksys::phys::NavMeshGoalQuery* mQuery = nullptr;
    // 0xa8: true while a safe-position query has been submitted to the nav mesh character.
    bool mSafePosQueryActive = false;
};
KSYS_CHECK_SIZE_NX150(HorseMoveToSafePos, 0xb0);

/// Processes the result of the safe-position query stored on @a nav_mesh and, if it succeeded,
/// submits a goal-position query. Returns false if the safe-position query failed.
/// The body (0x71001a25d4) has not been decompiled yet; only its signature is known.
bool submitNavMeshGoalQuery(HorseMoveToSafePos* action, ksys::phys::NavMeshCharacter* nav_mesh);

}  // namespace uking::action
