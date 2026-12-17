#include "Game/Actor/Action/actionSwitchElectricOn.h"

#include <math/seadMathCalcCommon.h>

#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/AS/asSequence.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actChemical.h"
#include "KingSystem/System/VFR.h"

namespace uking::action {

SwitchElectricOn::SwitchElectricOn(const InitArg& arg) : ksys::act::ai::Action(arg) {}

bool SwitchElectricOn::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void SwitchElectricOn::enter_(ksys::act::ai::InlineParamPack* params) {
    mActor->emitBasicSigOn();

    playAS("On", true, 0, 0, -1.0f);

    if (*mUseSklAnm_s)
        playAS("Charge", true, 1, 0, -1.0f);
}

void SwitchElectricOn::leave_() {
    ksys::act::ai::Action::leave_();
}

void SwitchElectricOn::loadParams_() {
    getStaticParam(&mElecReq_s, "ElecReq");
    getStaticParam(&mVolReq_s, "VolReq");
    getStaticParam(&mTargetVol_s, "TargetVol");
    getStaticParam(&mMinEnergyRate_s, "MinEnergyRate");
    getStaticParam(&mUseSklAnm_s, "UseSklAnm");
}

void SwitchElectricOn::calc_() {
    auto* actor = mActor;

    f32 ratio = 0.0f;
    if (auto* chemical = actor->getChemicalStuff()) {
        const f32 density = chemical->updateEnergyDensity(*mElecReq_s, *mVolReq_s,
                                                          ksys::VFR::instance()->getDeltaFrame());
        // The switch can only be turned off once the energy has been drained far enough.
        if (density <= *mMinEnergyRate_s)
            mFlags.set(Flag::Changeable);

        // The ratio of the chemical's energy density to the target volume.
        ratio = chemical->mEnergy / (*mTargetVol_s / chemical->mVolume);
    }

    if (*mUseSklAnm_s) {
        const f32 frame = actor->getASList()->getSequenceValue(1, 0, ksys::as::getSlotFrame, 0);
        const f32 new_frame = sead::Mathf::clamp(ratio * frame, 0.0f, frame);
        actor->getASList()->invokeSequenceFunction(1, 0, &ksys::as::Sequence::setFrame, new_frame);
    }
}

}  // namespace uking::action
