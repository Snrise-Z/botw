#pragma once

#include <math/seadVector.h>
#include "Game/Actor/AI/aiAppearFromTarget.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

class AppearFromTargetFrontAfterChase : public AppearFromTarget {
    SEAD_RTTI_OVERRIDE(AppearFromTargetFrontAfterChase, AppearFromTarget)
public:
    explicit AppearFromTargetFrontAfterChase(const InitArg& arg);
    ~AppearFromTargetFrontAfterChase() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    void appearAtPos(const sead::Vector3f& pos) override;

    /// Changes to the "湧出出現" child, passing it the position of the enemy target to appear at.
    void changeToSpawnAppearChild();

    // static_param at offset 0x90
    const float* mAppearDist_s{};
    /// Counted down before the appearing actor is made visible again.
    /* 0x98 */ ksys::Timer mTimer{0.0f, 0.0f};
};
KSYS_CHECK_SIZE_NX150(AppearFromTargetFrontAfterChase, 0xa8);

}  // namespace uking::ai
