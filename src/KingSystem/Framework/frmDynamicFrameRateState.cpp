#include "KingSystem/Framework/frmDynamicFrameRateState.h"

namespace ksys::frm {

DynamicFrameRateState::DynamicFrameRateState()
    : mDisplayRate(2), mMaximumRate(3), mLastTick(nn::os::GetSystemTick()), mMetricA(0),
      mMetricB(0), mThreshold(2.0f), mEnabled(true), mState{} {
    mCurrentRate = mDisplayRate;
    mPreviousRate = mDisplayRate;
    mTargetRate = mDisplayRate;
}

DynamicFrameRateState::~DynamicFrameRateState() = default;

}  // namespace ksys::frm
