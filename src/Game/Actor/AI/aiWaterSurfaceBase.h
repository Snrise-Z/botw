#pragma once

#include <math/seadVector.h>
#include <xlink2/xlink2HandleSLink.h>

#include "KingSystem/ActorSystem/actAiAi.h"

namespace aal {
class ShapeCube;
}

namespace uking::ai {

class WaterSurfaceBase : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(WaterSurfaceBase, ksys::act::ai::Ai)
public:
    explicit WaterSurfaceBase(const InitArg& arg);
    ~WaterSurfaceBase() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Emits the sound that is played while the water level is waiting to be changed.
    void emitWaitSound();
    /// Emits the sound that is played while the water level is moving.
    void startMoveSound();
    /// Fades out the sound that is played while the water level is moving.
    void stopMoveSound();

    // map_unit_param at offset 0x38
    const float* mFlowSpeedFactor_m{};
    // 0x40
    aal::ShapeCube* mShape{};
    // 0x48
    xlink2::HandleSLink mWaitSound;
    // 0x58
    xlink2::HandleSLink mMoveSound;
    // 0x68
    sead::Vector3f mHomePos = sead::Vector3f::zero;
};
KSYS_CHECK_SIZE_NX150(WaterSurfaceBase, 0x78);

}  // namespace uking::ai
