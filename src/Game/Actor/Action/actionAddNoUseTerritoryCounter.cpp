#include "Game/Actor/Action/actionAddNoUseTerritoryCounter.h"

#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

AddNoUseTerritoryCounter::AddNoUseTerritoryCounter(const InitArg& arg)
    : ksys::act::ai::Action(arg), mTimer(mActor) {}

AddNoUseTerritoryCounter::~AddNoUseTerritoryCounter() = default;

bool AddNoUseTerritoryCounter::init_(sead::Heap* heap) {
    *mIsUseTerritory_a = false;

    const s32 counter = *mCounter_s;
    mTimer.mState = 0;
    const s32 counter_end = static_cast<s32>(static_cast<f32>(counter) * 1.1f);
    mTimer.mMinWaitFrame = sead::Mathi::min(counter, counter_end);
    mTimer.mMaxWaitFrame = sead::Mathi::max(counter, counter_end);
    if (*mCamDist_s > 0.0f)
        mTimer.mCamDist = *mCamDist_s;

    return true;
}

// NON_MATCHING: identical logic; the compiler tests the wait-frame range with a dedicated
// compare-and-branch instead of using the subtraction's own flags.
void AddNoUseTerritoryCounter::enter_(ksys::act::ai::InlineParamPack* params) {
    if (isRootAiParamINot5()) {
        s32 wait_frame = mTimer.mMinWaitFrame;
        const s32 range = mTimer.mMaxWaitFrame - mTimer.mMinWaitFrame;
        if (range != 0)
            wait_frame += static_cast<s32>(sead::GlobalRandom::instance()->getU32(range));

        mTimer.mTimer = static_cast<f32>(wait_frame);
        if (mTimer.mState == 2)
            mTimer.mState = 0;
        if (*mTerritoryArea_m > 0.0f)
            *mIsUseTerritory_a = true;
    }
    mFlags.set(Flag::Changeable);
}

void AddNoUseTerritoryCounter::leave_() {
    ksys::act::ai::Action::leave_();
}

void AddNoUseTerritoryCounter::loadParams_() {
    getStaticParam(&mCounter_s, "Counter");
    getStaticParam(&mCamDist_s, "CamDist");
    getMapUnitParam(&mTerritoryArea_m, "TerritoryArea");
    getAITreeVariable(&mIsUseTerritory_a, "IsUseTerritory");
}

void AddNoUseTerritoryCounter::calc_() {
    if (!*mIsUseTerritory_a)
        return;

    const f32 prev = mTimer.mTimer;
    uking::act::updateLodNoCountTimer(&mTimer);
    if (prev < 0.0f)
        return;
    if (mTimer.mTimer < 0.0f)
        *mIsUseTerritory_a = false;
}

}  // namespace uking::action
