#include "Game/Actor/Action/actionGuardianAimBeam.h"

namespace uking::action {

// NON_MATCHING: the compiler emits the member zero-initializations in a different order.
GuardianAimBeam::GuardianAimBeam(const InitArg& arg) : ksys::act::ai::Action(arg) {}

GuardianAimBeam::~GuardianAimBeam() = default;

bool GuardianAimBeam::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void GuardianAimBeam::enter_(ksys::act::ai::InlineParamPack* params) {
    startAimBeam("");
}

void GuardianAimBeam::leave_() {
    uking::act::fadeBeamXLinks(&mAimBeamState);
}

void GuardianAimBeam::loadParams_() {
    getStaticParam(&mTargetOffset_s, "TargetOffset");
    getStaticParam(&mTargetOffsetY_s, "TargetOffsetY");
    getStaticParam(&mFluctuationRange_s, "FluctuationRange");
    getStaticParam(&mFluctuationTime_s, "FluctuationTime");
    getStaticParam(&mFluctuationSpan_s, "FluctuationSpan");
    getStaticParam(&mNodeName_s, "NodeName");
    getStaticParam(&mNodeOffset_s, "NodeOffset");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void GuardianAimBeam::calc_() {
    if (mAimBeamState.hasAimTimeElapsed()) {
        mAimBeamState.end("Target_End");
        setFinished();
        return;
    }

    mAimBeamState.update(*mTargetPos_d);
}

void GuardianAimBeam::startAimBeam(const char* beamEffectName) {
    mAimBeamState.init(mActor, "Target", "Laser", beamEffectName, "BeamSightSearch",
                       "BeamSightLocking", "BeamSightLocked", *mFluctuationRange_s,
                       *mFluctuationSpan_s, *mFluctuationTime_s, *mTargetOffsetY_s, *mTargetPos_d,
                       mNodeName_s, *mNodeOffset_s);
    mAimBeamState.setAimTime(getAimTime());
}

f32 GuardianAimBeam::getAimTime() {
    return 150.0f;
}

}  // namespace uking::action
