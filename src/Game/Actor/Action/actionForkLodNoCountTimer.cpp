#include "Game/Actor/Action/actionForkLodNoCountTimer.h"

#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>

namespace uking::action {

ForkLodNoCountTimer::ForkLodNoCountTimer(const InitArg& arg) : Fork(arg), mTimer(mActor) {}

ForkLodNoCountTimer::~ForkLodNoCountTimer() = default;

bool ForkLodNoCountTimer::init_(sead::Heap* heap) {
    if (!Fork::init_(heap))
        return false;

    mTimer.mState = !*mIsTrgStart_s;

    const s32 wait_frame = *mWaitFrame_s;
    const s32 wait_frame_end = wait_frame + *mWaitFrameRand_s;
    mTimer.mMinWaitFrame = sead::Mathi::min(wait_frame, wait_frame_end);
    mTimer.mMaxWaitFrame = sead::Mathi::max(wait_frame, wait_frame_end);
    mTimer.mCamDist = *mCamDist_s;
    return true;
}

// NON_MATCHING: the wait range is tested for zero with a comparison against the subtraction
// result, while the original tests the subtraction's own result.
void ForkLodNoCountTimer::enter_(ksys::act::ai::InlineParamPack* params) {
    Fork::enter_(params);

    s32 wait_frame = mTimer.mMinWaitFrame;
    const s32 range = mTimer.mMaxWaitFrame - mTimer.mMinWaitFrame;
    if (range != 0)
        wait_frame += static_cast<s32>(sead::GlobalRandom::instance()->getU32(range));

    mTimer.mTimer = static_cast<f32>(wait_frame);
    if (mTimer.mState == 2)
        mTimer.mState = 0;
    if (wait_frame < 0)
        setEndState();
}

void ForkLodNoCountTimer::leave_() {
    Fork::leave_();
}

void ForkLodNoCountTimer::loadParams_() {
    Fork::loadParams_();
    getStaticParam(&mWaitFrame_s, "WaitFrame");
    getStaticParam(&mWaitFrameRand_s, "WaitFrameRand");
    getStaticParam(&mCamDist_s, "CamDist");
    getStaticParam(&mIsTrgStart_s, "IsTrgStart");
}

void ForkLodNoCountTimer::calc_() {
    Fork::calc_();
    if (mTimer.mTimer < 0.0f) {
        setEndState();
        return;
    }

    uking::act::updateLodNoCountTimer(&mTimer);
}

}  // namespace uking::action
