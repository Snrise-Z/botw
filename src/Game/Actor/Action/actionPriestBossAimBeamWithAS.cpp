#include "Game/Actor/Action/actionPriestBossAimBeamWithAS.h"

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

PriestBossAimBeamWithAS::PriestBossAimBeamWithAS(const InitArg& arg) : PriestBossAimBeam(arg) {}

PriestBossAimBeamWithAS::~PriestBossAimBeamWithAS() {
    // Keep the derived vtable installed while the members are destroyed.
    asm volatile("" ::: "memory");
}

bool PriestBossAimBeamWithAS::init_(sead::Heap* heap) {
    return PriestBossAimBeam::init_(heap);
}

void PriestBossAimBeamWithAS::enter_(ksys::act::ai::InlineParamPack* params) {
    PriestBossAimBeam::enter_(params);
    playAS(mASName_s.cstr(), false, 0, 0, -1.0f);
    mIsAimStarted = false;
}

void PriestBossAimBeamWithAS::startAimBeam(const char* beamEffectName) {
    if (uking::ai::checkASTriggerEvent(mActor, 59, nullptr, 0, 0)) {
        PriestBossAimBeam::startAimBeam(beamEffectName);
        mIsAimStarted = true;
    }
}

void PriestBossAimBeamWithAS::calc_() {
    if (mIsAimStarted)
        PriestBossAimBeam::calc_();
    else
        startAimBeam("Aim");
}

void PriestBossAimBeamWithAS::leave_() {
    PriestBossAimBeam::leave_();
}

void PriestBossAimBeamWithAS::loadParams_() {
    PriestBossAimBeam::loadParams_();
    getStaticParam(&mASName_s, "ASName");
}

}  // namespace uking::action
