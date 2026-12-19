#include "Game/Actor/Action/actionPriestBossAimBeamWithAS.h"

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

PriestBossAimBeamWithAS::PriestBossAimBeamWithAS(const InitArg& arg) : PriestBossAimBeam(arg) {}

// NON_MATCHING: the complete-object destructor stores the derived vtable pointer before calling the
// base destructor; the compiler elides that store as dead, turning the destructor into a tail call
// to the base class's destructor. The behaviour is identical, only the code size differs.
PriestBossAimBeamWithAS::~PriestBossAimBeamWithAS() = default;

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
