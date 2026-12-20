#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>

#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class WarpToAnchor : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(WarpToAnchor, ksys::act::ai::Action)
public:
    explicit WarpToAnchor(const InitArg& arg);
    ~WarpToAnchor() override;

    bool init_(sead::Heap* heap) override;
    bool oneShot_() override;
    void loadParams_() override;

protected:
    /// Builds @ref mWarpMtx from the destination and direction parameters.
    virtual void calcWarpMatrix();

    // dynamic_param at offset 0x20
    float* mDirectionY_d{};
    // dynamic_param at offset 0x28
    float* mDestinationY_d{};
    // dynamic_param at offset 0x30
    float* mDestinationZ_d{};
    // dynamic_param at offset 0x38
    float* mDestinationX_d{};
    /// Warp transform built by calcWarpMatrix().
    sead::Matrix34f mWarpMtx;  // 0x40
    /// Scale of the actor being warped, used as the scale of the warp transform.
    sead::Vector3f mScale;  // 0x70
};
KSYS_CHECK_SIZE_NX150(WarpToAnchor, 0x80);

}  // namespace uking::action
