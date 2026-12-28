#pragma once

#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

class WarpToPos : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(WarpToPos, ksys::act::ai::Action)
public:
    explicit WarpToPos(const InitArg& arg);
    ~WarpToPos() override;

    bool init_(sead::Heap* heap) override;
    void loadParams_() override;
    bool oneShot_() override;

protected:
    // dynamic_param at offset 0x20
    sead::Vector3f* mTargetPos_d{};
    // dynamic_param at offset 0x28
    sead::Vector3f* mTargetRot_d{};

    sead::Matrix34f mWarpMtx = sead::Matrix34f::ident;
    sead::Vector3f mScale = sead::Vector3f::ones;

private:
    void updateWarpMtx() {
        const auto rotation = *mTargetRot_d * sead::Mathf::deg2rad(1.0f);
        mWarpMtx.makeSRT(mScale, rotation, *mTargetPos_d);
    }
};
KSYS_CHECK_SIZE_NX150(WarpToPos, 0x70);

}  // namespace uking::action
