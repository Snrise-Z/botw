#pragma once

#include <container/seadObjList.h>
#include <container/seadSafeArray.h>
#include <math/seadMathCalcCommon.h>
#include <math/seadVector.h>

#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actBaseProcHandle.h"

namespace uking::act {
class Swarm;
class SwarmUnitBird;
}  // namespace uking::act

namespace uking::action {

class SwarmGullMove : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(SwarmGullMove, ksys::act::ai::Action)
public:
    explicit SwarmGullMove(const InitArg& arg);
    ~SwarmGullMove() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x20
    sead::SafeString mASName_s{};
    // map_unit_param at offset 0x30
    const int* mSubUnitNum_m{};
    // map_unit_param at offset 0x38
    const float* mCreateMaxRadius_m{};
    // map_unit_param at offset 0x40
    const float* mCreateMinRadius_m{};
    // map_unit_param at offset 0x48
    const float* mCreateHeightRange_m{};
    // map_unit_param at offset 0x50
    const float* mRoundMaxRadius_m{};
    // map_unit_param at offset 0x58
    const float* mRoundMinRadius_m{};
    // map_unit_param at offset 0x60
    const float* mCrySoundIntervalMin_m{};
    // map_unit_param at offset 0x68
    const float* mCrySoundIntervalMax_m{};

private:
    struct DropRequest {
        ksys::act::BaseProcHandle handle;
        act::SwarmUnitBird* unit{};
        s32 conditionType = -1;
    };

    struct FlapSound {
        f32 distance = sead::Mathf::maxNumber();
        sead::Vector3f pos = sead::Vector3f::zero;
    };

    f32 getCryInterval() const;
    bool insertPosSortedByListenerDistance(const sead::Vector3f& pos);
    void emitQueuedFlapSounds();
    void handleUnitDamage(act::Swarm* swarm);
    bool isPendingDrop(const act::SwarmUnitBird* unit) const;
    void releaseReadyDeadUnitActors();
    void createDeadUnitActorInFreeSlot(act::SwarmUnitBird* unit, s32 condition_type);
    void createDeadUnitActorAtUnitTransform(const DropRequest& request);

    /* 0x70 */ sead::SafeArray<DropRequest, 10> mDropRequests;
    /* 0x1b0 */ sead::ObjList<FlapSound> mFlapSounds;
    /* 0x1e0 */ f32 mCryCooldown{};
};
KSYS_CHECK_SIZE_NX150(SwarmGullMove, 0x1e8);

}  // namespace uking::action
