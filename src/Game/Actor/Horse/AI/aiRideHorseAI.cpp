#include "Game/Actor/Horse/AI/aiRideHorseAI.h"

#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actRideable.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

RideHorseAI::RideHorseAI(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

RideHorseAI::~RideHorseAI() = default;

bool RideHorseAI::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

// NON_MATCHING: the original keeps the ride state word's full width when testing its flag bit,
// while this build narrows the load to the single byte (and bit) that the test needs. The branch,
// the flag tested and the result are identical.
void RideHorseAI::enter_(ksys::act::ai::InlineParamPack* params) {
    mFramesSinceEnter = 0;

    ksys::act::ActorLinkConstDataAccess accessor;
    if (!act::acquireRideActor(mActor, &accessor)) {
        setFailed();
        return;
    }

    auto* rideable = accessor.getRideable();
    if (rideable && (rideable->mProcLink.mRideState & 0x400)) {
        ksys::act::ai::InlineParamPack pack;
        pack.addBool(*mHasToPlayRidingOnAS_d, "HasToPlayRidingOnAS", -1);
        changeChild("なだめる", &pack);
    } else {
        ksys::act::ai::InlineParamPack pack;
        pack.addBool(*mHasToPlayRidingOnAS_d, "HasToPlayRidingOnAS", -1);
        changeChild("乗る", &pack);
    }
}

// NON_MATCHING: only code generation differs: the original keeps the ride state loads at full
// width and orders the two child-name comparison blocks differently from this build, which
// narrows the loads to the bytes it needs. The conditions and the values compared are identical.
void RideHorseAI::calc_() {
    if (++mFramesSinceEnter < 2)
        return;

    auto* rideActor = act::getRideActor(mActor);
    if (!rideActor)
        return;

    auto* riderLink = rideActor->getRiderLink();
    if (!riderLink) {
        setFailed();
        return;
    }

    auto* rideable = rideActor->getRideable();
    auto* child = getCurrentChild();
    const sead::SafeString name(child->getName());

    if (child->isFinished()) {
        if (rideable && (rideable->mProcLink.mRideState & 0x400) && (rideable->mFlags & 0x800)) {
            ksys::act::ai::InlineParamPack pack;
            pack.addBool(false, "HasToPlayRidingOnAS", -1);
            changeChild("なだめる", &pack);
        } else {
            ksys::act::ai::InlineParamPack pack;
            pack.addBool(false, "HasToPlayRidingOnAS", -1);
            changeChild("乗る", &pack);
        }
        return;
    }

    if (child->isFailed()) {
        setFailed();
        return;
    }

    if (!child->isChangeable())
        return;

    const u8 rideState = riderLink->mRideState;
    if (rideState == 0) {
        setFailed();
        return;
    }

    if (!rideable)
        return;

    if (rideable->mProcLink.mRideState & 0x400) {
        if (name == "乗る") {
            ksys::act::ai::InlineParamPack pack;
            pack.addBool(false, "HasToPlayRidingOnAS", -1);
            changeChild("なだめる", &pack);
        }
    } else if (name == "なだめる") {
        ksys::act::ai::InlineParamPack pack;
        pack.addBool(false, "HasToPlayRidingOnAS", -1);
        changeChild("乗る", &pack);
    }
}

void RideHorseAI::leave_() {
    ksys::act::ai::Ai::leave_();
}

void RideHorseAI::loadParams_() {
    getDynamicParam_2(&mHasToPlayRidingOnAS_d, "HasToPlayRidingOnAS");
}

}  // namespace uking::ai
