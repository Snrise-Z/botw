#pragma once

#include "Game/Actor/AI/aiDragonRoot.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class DragonFireRoot : public DragonRoot {
    SEAD_RTTI_OVERRIDE(DragonFireRoot, DragonRoot)
public:
    explicit DragonFireRoot(const InitArg& arg);
    ~DragonFireRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    void updateNearPlayerEffects() override;
    void createElementBall(const sead::Vector3f& pos) override;
    bool isDropReadyMaybe() override;

    /// Writes the position the demo camera should be placed at, and the position it should look
    /// at, for the shot of the dragon's head. Both are left untouched if the dragon has no Head
    /// bone.
    void calcHeadDemoCameraPos(sead::Vector3f& camera_pos, sead::Vector3f& view_pos);
};

}  // namespace uking::ai
