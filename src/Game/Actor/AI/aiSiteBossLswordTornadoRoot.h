#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>

#include "Game/Actor/actSiteBoss.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actBaseProcHandle.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

class SiteBossLswordTornadoRoot : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(SiteBossLswordTornadoRoot, ksys::act::ai::Ai)
public:
    explicit SiteBossLswordTornadoRoot(const InitArg& arg);
    ~SiteBossLswordTornadoRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool isChangeable() const override;

protected:
    void calc_() override;

    void changeToMoveChild();
    void changeToEmitChild();
    void changeToStandbyChild();

    // dynamic_param at offset 0x38
    sead::Vector3f* mTargetPos_d{};
    // dynamic_param at offset 0x40
    sead::Vector3f* mDestPos_d{};
    // dynamic_param at offset 0x48
    ksys::act::BaseProcLink* mTargetActor_d{};
    // 0x50
    sead::Matrix33f mRotationMtx;
    // 0x78
    ksys::act::BaseProcHandle mProcHandle;
    // 0x88
    ksys::Timer mTimer;
};
KSYS_CHECK_SIZE_NX150(SiteBossLswordTornadoRoot, 0x98);

}  // namespace uking::ai
