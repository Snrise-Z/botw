#include "Game/Actor/Action/actionWarpPlayerToDestination.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>

namespace uking::action {

WarpPlayerToDestination::WarpPlayerToDestination(const InitArg& arg) : DestPlayerWarpBase(arg) {}

WarpPlayerToDestination::~WarpPlayerToDestination() = default;

bool WarpPlayerToDestination::init_(sead::Heap* heap) {
    return DestPlayerWarpBase::init_(heap);
}

void WarpPlayerToDestination::enter_(ksys::act::ai::InlineParamPack* params) {
    DestPlayerWarpBase::enter_(params);
}

void WarpPlayerToDestination::leave_() {
    DestPlayerWarpBase::leave_();
}

void WarpPlayerToDestination::loadParams_() {
    DestPlayerWarpBase::loadParams_();
    getDynamicParam(&mDestinationX_d, "DestinationX");
    getDynamicParam(&mDestinationY_d, "DestinationY");
    getDynamicParam(&mDestinationZ_d, "DestinationZ");
    getDynamicParam(&mDirectionY_d, "DirectionY");
}

void WarpPlayerToDestination::calc_() {
    DestPlayerWarpBase::calc_();
}

// NON_MATCHING: only register allocation and store scheduling differ; the compiler materializes
// the matrix with paired stores instead of packing vector registers, so the function is slightly
// smaller. The computed matrix is identical. Codegen only.
void WarpPlayerToDestination::calcWarpDestMtx() {
    const sead::Vector3f pos(*mDestinationX_d, *mDestinationY_d, *mDestinationZ_d);
    mWarpDestMtx.makeSRT(mPlayerScale,
                         sead::Vector3f(0.0f, sead::Mathf::deg2rad(*mDirectionY_d), 0.0f), pos);
}

}  // namespace uking::action
