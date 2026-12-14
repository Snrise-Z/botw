#pragma once

#include <math/seadVector.h>
#include "Game/Actor/AI/aiAnimalRndMove.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

class AnimalRoam : public AnimalRndMove {
    SEAD_RTTI_OVERRIDE(AnimalRoam, AnimalRndMove)
public:
    explicit AnimalRoam(const InitArg& arg);
    ~AnimalRoam() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    bool requestMoveInDir(const sead::Vector3f* dir) override;
    bool hasPathToGoal() override;

    virtual void changeToWait();
    virtual void changeToMove();
    virtual bool shouldRequestMove();
    virtual bool shouldStartMove();
    virtual bool getMoveTargetPos(sead::Vector3f* out);

    // static_param at offset 0xa8
    const int* mFinishChangeCount_s{};
    // static_param at offset 0xb0
    const float* mLimitRadius_s{};
    // static_param at offset 0xb8
    const float* mChangeWaitRate_s{};
    // static_param at offset 0xc0
    const float* mFramesStuckOnTerrainAction_s{};
    // static_param at offset 0xc8
    const bool* mIsSendGoalPos_s{};
    // static_param at offset 0xd0
    const bool* mCheckValidStartPos_s{};
    // static_param at offset 0xd8
    const bool* mCheckLOS_s{};

    // 0xe0
    sead::Vector3f mStartPos;
    // 0xec
    ksys::Timer mWaitTimer{};
};

KSYS_CHECK_SIZE_NX150(AnimalRoam, 0xf8);

}  // namespace uking::ai
