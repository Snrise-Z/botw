#pragma once

#include <container/seadSafeArray.h>

#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actBaseProcHandle.h"
#include "KingSystem/System/Timer.h"

namespace uking::act {
class Swarm;
class SwarmUnitBase;
}  // namespace uking::act

namespace uking::action {

class SwarmDamagedBase : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(SwarmDamagedBase, ksys::act::ai::Action)
public:
    explicit SwarmDamagedBase(const InitArg& arg);
    ~SwarmDamagedBase() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    virtual void updateSwarmMembersMove(act::Swarm* swarm);

    void requestCreateDropActor(act::SwarmUnitBase* unit, s32 condition_type);
    bool isUnitPendingDropCreation(const act::SwarmUnitBase* unit) const;
    static f32 alignOffsetWithDamage(f32 offset, f32 direction);

    // static_param at offset 0x20
    const int* mIgnoreHitGroundTime_s{};
    // static_param at offset 0x28
    const int* mTime_s{};
    // static_param at offset 0x30
    const float* mRiseSpeedMin_s{};
    // static_param at offset 0x38
    const float* mSubAccRateMin_s{};
    // static_param at offset 0x40
    const float* mSubAccRateMax_s{};
    // static_param at offset 0x48
    const float* mSpeed_s{};
    // static_param at offset 0x50
    const bool* mIsCreateDeadActor_s{};
    // map_unit_param at offset 0x58
    const int* mSubUnitNum_m{};
    // map_unit_param at offset 0x60
    const int* mPatternID_m{};

private:
    struct DropRequest {
        ksys::act::BaseProcHandle handle;
        act::SwarmUnitBase* unit{};
        s32 conditionType = -1;
    };

    void updateDropActorCreation();
    void requestCreateDropActorAtMemberPos(const DropRequest& request);
    void finishPendingDrops();

    /* 0x68 */ ksys::Timer mTimer;
    /* 0x78 */ sead::SafeArray<DropRequest, 10> mDropRequests;
};
KSYS_CHECK_SIZE_NX150(SwarmDamagedBase, 0x1b8);

inline f32 SwarmDamagedBase::alignOffsetWithDamage(f32 offset, f32 direction) {
    if (direction < -0.1f)
        return -(offset > 0.0f ? offset : -offset);
    if (direction > 0.1f)
        return offset > 0.0f ? offset : -offset;
    return offset;
}

}  // namespace uking::action
