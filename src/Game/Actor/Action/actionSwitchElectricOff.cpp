#include "Game/Actor/Action/actionSwitchElectricOff.h"

#include <math/seadMathCalcCommon.h>

#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/AS/asSequence.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actChemical.h"

namespace uking::action {

SwitchElectricOff::SwitchElectricOff(const InitArg& arg) : ksys::act::ai::Action(arg) {}

bool SwitchElectricOff::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void SwitchElectricOff::enter_(ksys::act::ai::InlineParamPack* params) {
    mActor->emitBasicSigOff();
    mFlags.set(Flag::Changeable);

    playAS("Off", true, 0, 0, -1.0f);

    if (*mUseSklAnm_s)
        playAS("Charge", true, 1, 0, -1.0f);
}

void SwitchElectricOff::leave_() {
    ksys::act::ai::Action::leave_();
}

void SwitchElectricOff::loadParams_() {
    getStaticParam(&mVolReq_s, "VolReq");
    getStaticParam(&mTargetVol_s, "TargetVol");
    getStaticParam(&mUseSklAnm_s, "UseSklAnm");
}

void SwitchElectricOff::calc_() {
    auto* actor = mActor;

    f32 energy_ratio = 0.0f;
    if (auto* chemical = actor->getChemicalStuff()) {
        // The ratio of the chemical's energy density to the target volume.
        energy_ratio = chemical->mEnergy / (*mTargetVol_s / chemical->mVolume);
    }

    if (*mUseSklAnm_s) {
        const f32 frame = actor->getASList()->getSequenceValue(1, 0, ksys::as::getSlotFrame, 0);
        const f32 new_frame = sead::Mathf::clamp(energy_ratio * frame, 0.0f, frame);
        actor->getASList()->invokeSequenceFunction(1, 0, &ksys::as::Sequence::setFrame, new_frame);
    }
}

}  // namespace uking::action
