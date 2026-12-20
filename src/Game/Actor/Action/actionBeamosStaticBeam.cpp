#include "Game/Actor/Action/actionBeamosStaticBeam.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/Thread/Message.h"
#include "KingSystem/XLink/xlinkActorEffects.h"

namespace uking::action {

// Message 0x03000003: asks the beam actor to stop firing.
static constexpr u32 cBeamStopMessageType = 0x03000003;
// Message 0x03000004: asks the beam actor to start firing.
static constexpr u32 cBeamStartMessageType = 0x03000004;

BeamosStaticBeam::BeamosStaticBeam(const InitArg& arg) : StopASPlay(arg) {
    uking::act::initBeamHelper(&mBeamHelper, getActor());
    _168 = false;
}

BeamosStaticBeam::~BeamosStaticBeam() {
    uking::act::finalizeBeamActor(&mBeamHelper);
}

// NON_MATCHING: instruction scheduling and register allocation only: the address of the fallback
// BeamRange parameter is computed in the register that is reused for the selected parameter
// pointer and the remaining call argument setup is scheduled slightly later than in the original.
// The same values are passed to createBeamActor in the same order.
bool BeamosStaticBeam::init_(sead::Heap* heap) {
    uking::act::createBeamActor(&mBeamHelper, heap, mBeamActorName_s, mBeamActorKey_s,
                                mBeamBoneName_s, *mMuzzleOffset_s, *mBeamDirection_s,
                                *mBeamRange_m > 0.0f ? *mBeamRange_m : *mBeamRange_s, 1.0f, -1);
    return true;
}

void BeamosStaticBeam::enter_(ksys::act::ai::InlineParamPack* params) {
    StopASPlay::enter_(params);
    mFlags.set(Flag::Changeable);
    uking::act::requestLinkedBeamCollisionGroupSyncMaybe(&mBeamHelper);
    uking::act::sendBeamStartMessage(&mBeamHelper, false);
}

void BeamosStaticBeam::leave_() {
    uking::act::sendBeamStopMessage(&mBeamHelper, false);
    StopASPlay::leave_();
}

void BeamosStaticBeam::loadParams_() {
    StopASPlay::loadParams_();
    getStaticParam(&mBeamRange_s, "BeamRange");
    getStaticParam(&mBeamSpeed_s, "BeamSpeed");
    getStaticParam(&mUseDynamicCutting_s, "UseDynamicCutting");
    getStaticParam(&mBeamBoneName_s, "BeamBoneName");
    getStaticParam(&mBeamActorName_s, "BeamActorName");
    getStaticParam(&mBeamActorKey_s, "BeamActorKey");
    getStaticParam(&mMuzzleOffset_s, "MuzzleOffset");
    getStaticParam(&mBeamDirection_s, "BeamDirection");
    getMapUnitParam(&mBeamRange_m, "BeamRange");
}

void BeamosStaticBeam::calc_() {
    StopASPlay::calc_();

    auto* actor = getActor();
    if (actor->getXLink()->mFlags & u32(ksys::xlink::ActorEffects::Flag::InSoundShieldingArea))
        uking::act::registerBeamActorInSoundShieldingArea(&mBeamHelper, actor);

    uking::act::updateBeamActor(&mBeamHelper);
}

bool BeamosStaticBeam::handleMessage_(const ksys::Message& message) {
    if (message.getType().value == cBeamStopMessageType)
        uking::act::sendBeamStopMessage(&mBeamHelper, true);
    else if (message.getType().value == cBeamStartMessageType)
        uking::act::sendBeamStartMessage(&mBeamHelper, true);

    return false;
}

void BeamosStaticBeam::getMuzzleOffsetAndBeamDir(sead::Vector3f* muzzle_offset,
                                                 sead::Vector3f* beam_dir) const {
    if (muzzle_offset) {
        sead::Vector3f offset = *mMuzzleOffset_s;

        const sead::Vector3f& scale = getActor()->getScale();
        if (!scale.equals(sead::Vector3f::ones, sead::Mathf::epsilon())) {
            offset.x *= scale.x;
            offset.y *= scale.y;
            offset.z *= scale.z;
        }
        *muzzle_offset = offset;
    }

    if (beam_dir) {
        sead::Vector3f dir = *mBeamDirection_s;
        dir.normalize();
        *beam_dir = dir;
    }
}

}  // namespace uking::action
