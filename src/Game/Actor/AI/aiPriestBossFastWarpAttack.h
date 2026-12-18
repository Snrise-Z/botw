#pragma once

#include <math/seadVector.h>

#include "Game/Actor/AI/aiSiteBossSwordApproachRoot.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class PriestBossFastWarpAttack : public SiteBossSwordApproachRoot {
    SEAD_RTTI_OVERRIDE(PriestBossFastWarpAttack, SiteBossSwordApproachRoot)
public:
    explicit PriestBossFastWarpAttack(const InitArg& arg);
    ~PriestBossFastWarpAttack() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    bool updateMoveDstPos() override;
    void changeToMoveStart() override;
    void changeToSlowMove() override;
    bool shouldStartMove() override;

    /// After image positions recorded when the attack started. They are handed to the slow move
    /// action when the warp slows down.
    // 0xc0
    sead::Vector3f mSavedAfterImagePos[4];
    /// Whether the recorded positions have been filled in.
    // 0xf0
    bool mIsAfterImagePosSaved = false;
};
KSYS_CHECK_SIZE_NX150(PriestBossFastWarpAttack, 0xf8);

}  // namespace uking::ai
