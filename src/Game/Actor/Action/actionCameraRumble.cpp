#include "Game/Actor/Action/actionCameraRumble.h"

#include <math/seadMathCalcCommon.h>

#include "KingSystem/System/Vibration.h"

namespace uking::action {

CameraRumble::CameraRumble(const InitArg& arg) : ksys::act::ai::Action(arg) {}

bool CameraRumble::oneShot_() {
    if (auto* vibration = ksys::Vibration::instance()) {
        mCount = static_cast<u8>(sead::Mathi::clamp(*mCount_d, 1, 255));

        const s32 pattern = *mPattern_d;
        const f32 power = *mPower_d;
        const sead::Vector3f& axis = *mSideways_d ? sead::Vector3f::ex : sead::Vector3f::ey;
        const ksys::Vibration::Request request{pattern,
                                               sead::Vector3f::zero,
                                               ksys::Vibration::cFlagSkipRangeCheck,
                                               nullptr,
                                               axis,
                                               mCount,
                                               power,
                                               100.0f};
        vibration->start(request);
    }
    return true;
}

void CameraRumble::loadParams_() {
    getDynamicParam_2(&mPattern_d, "Pattern");
    getDynamicParam_2(&mCount_d, "Count");
    getDynamicParam_2(&mPower_d, "Power");
    getDynamicParam_2(&mSideways_d, "Sideways");
}

}  // namespace uking::action
