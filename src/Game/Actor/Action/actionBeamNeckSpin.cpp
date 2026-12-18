#include "Game/Actor/Action/actionBeamNeckSpin.h"

#include "Game/Actor/actBeamHelper.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::action {

// Message 0x03000003: asks the beam actor to stop firing.
static constexpr u32 cBeamStopMessageType = 0x03000003;
// Message 0x03000004: asks the beam actor to start firing.
static constexpr u32 cBeamStartMessageType = 0x03000004;

BeamNeckSpin::BeamNeckSpin(const InitArg& arg) : NeckSpin(arg) {
    uking::act::initBeamHelper(&mBeamHelper, getActor());
}

BeamNeckSpin::~BeamNeckSpin() {
    uking::act::finalizeBeamActor(&mBeamHelper);
}

// NON_MATCHING: instruction scheduling/register allocation only: the muzzle offset and beam
// direction pointers are loaded slightly earlier, which rotates the registers the last call
// arguments are passed in.
bool BeamNeckSpin::init_(sead::Heap* heap) {
    if (!NeckSpin::init_(heap))
        return false;

    uking::act::createBeamActor(&mBeamHelper, heap, getBeamActorName(), getBeamActorKey(),
                                mBeamBoneName_s, *mMuzzleOffset_s, *mBeamDirection_s,
                                *mBeamRange_m > 0.0f ? *mBeamRange_m : *mBeamRange_s, 1.0f,
                                getMaxLengthTime());
    return true;
}

void BeamNeckSpin::enter_(ksys::act::ai::InlineParamPack* params) {
    NeckSpin::enter_(params);
    mFlags.set(Flag::Changeable);
    uking::act::sendBeamStartMessage(&mBeamHelper, false);
}

void BeamNeckSpin::leave_() {
    uking::act::sendBeamStopMessage(&mBeamHelper, false);
    NeckSpin::leave_();
}

void BeamNeckSpin::loadParams_() {
    NeckSpin::loadParams_();
    getStaticParam(&mBeamRange_s, "BeamRange");
    getStaticParam(&mBeamBoneName_s, "BeamBoneName");
    getStaticParam(&mBeamActorKey_s, "BeamActorKey");
    getStaticParam(&mBeamActorName_s, "BeamActorName");
    getStaticParam(&mMuzzleOffset_s, "MuzzleOffset");
    getStaticParam(&mBeamDirection_s, "BeamDirection");
    getMapUnitParam(&mBeamRange_m, "BeamRange");
}

void BeamNeckSpin::calc_() {
    NeckSpin::calc_();
    uking::act::updateBeamActor(&mBeamHelper);
}

bool BeamNeckSpin::handleMessage_(const ksys::Message& message) {
    if (message.getType().value == cBeamStopMessageType)
        uking::act::sendBeamStopMessage(&mBeamHelper, true);
    else if (message.getType().value == cBeamStartMessageType)
        uking::act::sendBeamStartMessage(&mBeamHelper, true);

    return false;
}

const sead::SafeString& BeamNeckSpin::getBeamActorName() const {
    return mBeamActorName_s;
}

const sead::SafeString& BeamNeckSpin::getBeamActorKey() const {
    return mBeamActorKey_s;
}

s32 BeamNeckSpin::getMaxLengthTime() const {
    return -1;
}

}  // namespace uking::action
