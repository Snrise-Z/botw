#pragma once

#include <math/seadMatrix.h>
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

class SwimEnemyRoam : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(SwimEnemyRoam, ksys::act::ai::Ai)
public:
    explicit SwimEnemyRoam(const InitArg& arg);
    ~SwimEnemyRoam() override;

    bool isChangeable() const override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x38
    const float* mRoamRadius_s{};
    // static_param at offset 0x40
    const float* mRoamRatio_s{};
    // static_param at offset 0x48
    const float* mRoamXRadius_s{};
    // static_param at offset 0x50
    const float* mRoamZRadius_s{};

private:
    void changeToRoam();
    void changeToWanderPrepareChild();
    bool calcRoamPos(sead::Vector3f* pos);

    sead::Vector3f mPreparePos{0.0f, 0.0f, 0.0f};
    sead::Vector3f mRoamCenter{0.0f, 0.0f, 0.0f};
    f32 mRoamAngle = 0.0f;
    sead::Matrix34f mRoamStartMtx;
    ksys::Timer mSteepContactTimer{0.0f, 0.0f};
};
KSYS_CHECK_SIZE_NX150(SwimEnemyRoam, 0xb0);

}  // namespace uking::ai
