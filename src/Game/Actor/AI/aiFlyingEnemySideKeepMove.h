#pragma once

#include "Game/Actor/AI/aiFlyingEnemyDistanceKeepMove.h"
#include "Game/Actor/actActorFrameCounter.h"

namespace uking::ai {

class FlyingEnemySideKeepMove : public FlyingEnemyDistanceKeepMove {
    SEAD_RTTI_OVERRIDE(FlyingEnemySideKeepMove, FlyingEnemyDistanceKeepMove)
public:
    explicit FlyingEnemySideKeepMove(const InitArg& arg);
    ~FlyingEnemySideKeepMove() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    void getKeepDir(sead::Vector3f* dir) override;
    virtual void calcSideKeepDirPositive(sead::Vector3f* dir);
    virtual void calcSideKeepDirNegative(sead::Vector3f* dir);

    void updateSideDirection();

    // static_param at offset 0x80
    const int* mSideDirType_s{};

    /* 0x88 */ sead::Vector3f mKeepDir;
    /* 0x98 */ ActorFrameCounter mSideCheckTimer{nullptr};
};
KSYS_CHECK_SIZE_NX150(FlyingEnemySideKeepMove, 0xa8);

}  // namespace uking::ai
