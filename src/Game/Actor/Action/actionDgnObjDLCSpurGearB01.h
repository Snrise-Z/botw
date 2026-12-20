#pragma once

#include <math/seadVector.h>

#include "Game/Actor/Action/actionGearRotate.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

/// Gear rotate action used by the spur gear in the Final Trial (DLC).
class DgnObjDLCSpurGearB01 : public GearRotate {
    SEAD_RTTI_OVERRIDE(DgnObjDLCSpurGearB01, GearRotate)
public:
    explicit DgnObjDLCSpurGearB01(const InitArg& arg);
    ~DgnObjDLCSpurGearB01() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Rotation base of the gear from the last frame the physics simulation was not paused; used
    /// to keep GearRotate::mPrevBaseVec frozen while the simulation is paused.
    /* 0x78 */ sead::Vector3f mUnpausedBaseVec = sead::Vector3f::zero;
};
KSYS_CHECK_SIZE_NX150(DgnObjDLCSpurGearB01, 0x88);

}  // namespace uking::action
