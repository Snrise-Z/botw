#pragma once

#include "Game/Actor/AI/aiDragonRoot.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class DragonElecRoot : public DragonRoot {
    SEAD_RTTI_OVERRIDE(DragonElecRoot, DragonRoot)
public:
    explicit DragonElecRoot(const InitArg& arg);
    ~DragonElecRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    void updateNearPlayerEffects() override;
    void createElementBall(const sead::Vector3f& pos) override;
};

}  // namespace uking::ai
