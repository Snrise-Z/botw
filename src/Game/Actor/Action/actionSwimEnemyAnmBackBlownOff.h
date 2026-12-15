#pragma once

#include <math/seadMatrix.h>

#include "Game/Actor/Action/actionSwimEnemyBlownOffBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class SwimEnemyAnmBackBlownOff : public SwimEnemyBlownOffBase {
    SEAD_RTTI_OVERRIDE(SwimEnemyAnmBackBlownOff, SwimEnemyBlownOffBase)
public:
    explicit SwimEnemyAnmBackBlownOff(const InitArg& arg);
    ~SwimEnemyAnmBackBlownOff() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    void updateBlownOffMotion() override;

    // static_param at offset 0x70
    const float* mRotSpeed_s{};
    // 0x78
    sead::Matrix33f mRotationMtx;
    // 0x9c
    sead::Vector3f mBlownOffDir;
};

}  // namespace uking::action
