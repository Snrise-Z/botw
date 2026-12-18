#pragma once

#include <math/seadVector.h>

#include "Game/Actor/AI/aiEnemyNormal.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ai {

class GanonGrudgeNormal : public EnemyNormal {
    SEAD_RTTI_OVERRIDE(GanonGrudgeNormal, EnemyNormal)
public:
    explicit GanonGrudgeNormal(const InitArg& arg);
    ~GanonGrudgeNormal() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    void calc_() override;

    void changeToWaitOrGiveUpByHomeDist() override;
    void changeToInitialState() override;
    void getTerritoryCenterPos(sead::Vector3f* pos) override;

protected:
    // 0x3d0: the actor's position at the last "appear" state; returned as the territory centre.
    sead::Vector3f mTerritoryCenterPos{0.0f, 0.0f, 0.0f};
};

}  // namespace uking::ai
