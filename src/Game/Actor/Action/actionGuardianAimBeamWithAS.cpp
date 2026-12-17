#include "Game/Actor/Action/actionGuardianAimBeamWithAS.h"

#include "Game/Actor/AI/aiUtil.h"

namespace uking::action {

GuardianAimBeamWithAS::GuardianAimBeamWithAS(const InitArg& arg) : GuardianAimBeam(arg) {}

// The compiler would otherwise elide the vtable-pointer store, because this destructor has no
// work of its own and the base destructor is out-of-line; the barrier keeps the original's store.
GuardianAimBeamWithAS::~GuardianAimBeamWithAS() {
    asm("");
}

bool GuardianAimBeamWithAS::init_(sead::Heap* heap) {
    return GuardianAimBeam::init_(heap);
}

void GuardianAimBeamWithAS::enter_(ksys::act::ai::InlineParamPack* params) {
    GuardianAimBeam::enter_(params);

    playAS(mASName_s.cstr(), false, 0, 0, -1.0f);
    mAimBeamActive = false;
    if (*mIsChangeable_s)
        mFlags.set(Flag::Changeable);
}

void GuardianAimBeamWithAS::leave_() {
    GuardianAimBeam::leave_();
}

void GuardianAimBeamWithAS::loadParams_() {
    GuardianAimBeam::loadParams_();
    getStaticParam(&mIsChangeable_s, "IsChangeable");
    getStaticParam(&mASName_s, "ASName");
}

void GuardianAimBeamWithAS::calc_() {
    if (!mAimBeamActive) {
        startAimBeam("Aim");
        return;
    }

    GuardianAimBeam::calc_();
}

void GuardianAimBeamWithAS::startAimBeam(const char* beamEffectName) {
    if (uking::ai::checkASTriggerEvent(getActor(), 0x3b, nullptr, 0, 0)) {
        GuardianAimBeam::startAimBeam(beamEffectName);
        mAimBeamActive = true;
    }
}

f32 GuardianAimBeamWithAS::getAimTime() {
    return *mFluctuationTime_s;
}

}  // namespace uking::action
