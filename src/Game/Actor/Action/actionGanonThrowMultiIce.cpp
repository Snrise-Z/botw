#include "Game/Actor/Action/actionGanonThrowMultiIce.h"

#include "Game/Actor/AI/aiUtil.h"

namespace uking::action {

// NON_MATCHING: the compiler orders the member initialisation stores differently (it writes the
// trailing int and the SafeString fields as separate stores instead of coalescing them); every
// field is initialised to the same value. Codegen only.
GanonThrowMultiIce::GanonThrowMultiIce(const InitArg& arg) : GanonThrowFireBall(arg) {}

// NON_MATCHING: the compiler omits the (redundant for a most-derived object) store of the derived
// vtable pointer, leaving only the tail call to the base destructor; destruction order is
// unchanged. Codegen only.
GanonThrowMultiIce::~GanonThrowMultiIce() = default;

bool GanonThrowMultiIce::init_(sead::Heap* heap) {
    return GanonThrowFireBall::init_(heap);
}

void GanonThrowMultiIce::enter_(ksys::act::ai::InlineParamPack* params) {
    GanonThrowFireBall::enter_(params);
    mNextPartsIndex = 1;
    mNextBallIndex = 0;
    mJustEntered = true;
}

void GanonThrowMultiIce::leave_() {
    GanonThrowFireBall::leave_();
}

void GanonThrowMultiIce::loadParams_() {
    GanonThrowFireBall::loadParams_();
    getStaticParam(&mThrowNumAtSameTiming_s, "ThrowNumAtSameTiming");
    getDynamicParam(&mThrowPartsName1_d, "ThrowPartsName1");
    getDynamicParam(&mThrowPartsName2_d, "ThrowPartsName2");
    getDynamicParam(&mThrowPartsName3_d, "ThrowPartsName3");
    getDynamicParam(&mThrowPartsName4_d, "ThrowPartsName4");
    getDynamicParam(&mThrowPartsName5_d, "ThrowPartsName5");
    getDynamicParam(&mThrowPartsName6_d, "ThrowPartsName6");
    getDynamicParam(&mThrowPartsName7_d, "ThrowPartsName7");
    getDynamicParam(&mThrowPartsName8_d, "ThrowPartsName8");
}

// NON_MATCHING: the compiler lays out the loop-continuation test as two separate branches instead
// of the original's single combined comparison; the loop bounds and the calls are identical.
// Codegen only.
void GanonThrowMultiIce::calc_() {
    GanonThrowFireBall::calc_();

    if (mJustEntered) {
        mJustEntered = false;
        return;
    }

    if (mNextPartsIndex >= 1 && mNextPartsIndex <= 7) {
        placePartsActorAtWeaponL(mNextPartsIndex);
        ++mNextPartsIndex;
    }

    if (!uking::ai::checkASTriggerEvent(mActor, 71, nullptr, 0, 0))
        return;

    const s32 start = mNextBallIndex;
    if (start > 7)
        return;

    s32 i = 0;
    do {
        throwBall(start + i);
        ++mNextBallIndex;
        ++i;
    } while (i < *mThrowNumAtSameTiming_s && start + i < 8);
}

const sead::SafeString& GanonThrowMultiIce::getBallActorName(s32 index) const {
    switch (index) {
    case 0:
        return GanonThrowFireBall::getBallActorName(0);
    case 1:
        return mThrowPartsName1_d;
    case 2:
        return mThrowPartsName2_d;
    case 3:
        return mThrowPartsName3_d;
    case 4:
        return mThrowPartsName4_d;
    case 5:
        return mThrowPartsName5_d;
    case 6:
        return mThrowPartsName6_d;
    case 7:
        return mThrowPartsName7_d;
    case 8:
        return mThrowPartsName8_d;
    default:
        return GanonThrowFireBall::getBallActorName(0);
    }
}

void GanonThrowMultiIce::getBallSpawnOffset(sead::Vector3f* out, s32) const {
    GanonThrowFireBall::getBallSpawnOffset(out, 0);
}

}  // namespace uking::action
