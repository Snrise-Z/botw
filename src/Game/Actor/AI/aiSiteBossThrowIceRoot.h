#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>

#include "Game/Actor/actSiteBoss.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

class SiteBossThrowIceRoot : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(SiteBossThrowIceRoot, ksys::act::ai::Ai)
public:
    explicit SiteBossThrowIceRoot(const InitArg& arg);
    ~SiteBossThrowIceRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    void changeToFireProjectileChild(const sead::Vector3f& pos);

    // static_param at offset 0x38
    const int* mIgnitionNum_s{};
    // static_param at offset 0x40
    sead::SafeString mThrowActorName_s{};
    // dynamic_param at offset 0x50
    sead::Vector3f* mTargetPos_d{};
    // dynamic_param at offset 0x58
    ksys::act::BaseProcLink* mTargetActor_d{};
    // 0x60
    bool mIsWaitingForChildDevices{};
    // 0x64
    sead::Matrix33f mRotationMtx;
    // 0x88
    ksys::Timer mTimer{};
};
KSYS_CHECK_SIZE_NX150(SiteBossThrowIceRoot, 0x98);

}  // namespace uking::ai
