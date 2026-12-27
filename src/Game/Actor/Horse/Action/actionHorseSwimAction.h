#pragma once

#include "Game/Actor/Horse/Action/actionHorseSwim.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace ksys::phys {
class NavMeshCharacter;
class NavMeshGoalQuery;
}  // namespace ksys::phys

namespace uking::action {

class HorseSwimAction : public HorseSwim {
    SEAD_RTTI_OVERRIDE(HorseSwimAction, HorseSwim)
public:
    explicit HorseSwimAction(const InitArg& arg);
    ~HorseSwimAction() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x20
    const float* mLandSearchRadius_s{};
    // static_param at offset 0x28
    const float* mLandSearchNormalCos_s{};
    // static_param at offset 0x30
    const float* mLandSearchMinArea_s{};
    // static_param at offset 0x38
    const float* mLandSearchIntervalFrames_s{};
    // static_param at offset 0x40
    const float* mResolvePenetrationRadiusScale_s{};
    // static_param at offset 0x48
    const float* mResolvePenetrationSearchRadius_s{};

private:
    void startLandSearch(ksys::phys::NavMeshCharacter* nav_mesh);
    bool requestNavMeshQuery(ksys::phys::NavMeshCharacter* nav_mesh);
    /// Uses the new goal if it is closer than the current one (0x7100e5816c).
    bool applyNavMeshQueryResult(ksys::phys::NavMeshCharacter* nav_mesh);

    f32 mLandSearchTimer = 0.0f;
    ksys::phys::NavMeshGoalQuery* mQuery = nullptr;
    bool mLandSearchActive = false;
};
KSYS_CHECK_SIZE_NX150(HorseSwimAction, 0x68);

}  // namespace uking::action
