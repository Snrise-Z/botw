#pragma once

#include "Game/Actor/Action/actionFork.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class ForkMoveDistanceCheckByDistance : public Fork {
    SEAD_RTTI_OVERRIDE(ForkMoveDistanceCheckByDistance, Fork)
public:
    explicit ForkMoveDistanceCheckByDistance(const InitArg& arg);
    ~ForkMoveDistanceCheckByDistance() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Returns the distance the actor has to move for the action to end.
    virtual f32 getDistanceThreshold() const;

    // static_param at offset 0x30
    const bool* mIsCheckOnlyXZ_s{};
    // The actor position captured when the action was entered.
    sead::Vector3f mStartPos{};
};

KSYS_CHECK_SIZE_NX150(ForkMoveDistanceCheckByDistance, 0x48);

}  // namespace uking::action
