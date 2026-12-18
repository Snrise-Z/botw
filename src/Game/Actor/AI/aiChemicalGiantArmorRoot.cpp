#include "Game/Actor/AI/aiChemicalGiantArmorRoot.h"

#include <math/seadMathCalcCommon.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actChemical.h"
#include "KingSystem/System/VFR.h"

namespace uking::ai {

ChemicalGiantArmorRoot::ChemicalGiantArmorRoot(const InitArg& arg) : GiantArmorRoot(arg) {}

ChemicalGiantArmorRoot::~ChemicalGiantArmorRoot() = default;

bool ChemicalGiantArmorRoot::init_(sead::Heap* heap) {
    return GiantArmorRoot::init_(heap);
}

void ChemicalGiantArmorRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    GiantArmorRoot::enter_(params);
    mIsElectricDischargeActive = false;
    mElectricDischargeEnergy = 0.0f;
}

void ChemicalGiantArmorRoot::calc_() {
    GiantArmorRoot::calc_();

    if (mIsElectricDischargeActive)
        updateElectricDischarge();

    if (auto* chemical = mActor->getChemicalStuff()) {
        if (!mIsElectricDischargeActive && chemical->mEnergyDensity > 0.0f) {
            mIsElectricDischargeActive = true;
            return;
        }
    }

    if (auto* chemical = mActor->getChemicalStuff()) {
        if (mIsElectricDischargeActive) {
            // The element has run out of energy, so stop discharging.
            if (chemical->mEnergyDensity > 0.0f)
                return;
            mIsElectricDischargeActive = false;
            mElectricDischargeEnergy = 0.0f;
        }
    }
}

// NON_MATCHING: codegen only. The VFR singleton pointer needs one more callee-saved register
// than in the original, which reuses the register that held `this` because it is dead by then;
// this only changes how the stack frame is set up and where the core number temporary is kept.
// The instructions and the behaviour are otherwise identical.
void ChemicalGiantArmorRoot::updateElectricDischarge() {
    auto* chemical = mActor->getChemicalStuff();
    if (!chemical)
        return;

    mElectricDischargeEnergy = sead::Mathf::max(mElectricDischargeEnergy, chemical->mEnergy);
    const f32 energy_density = chemical->mEnergyDensity;

    // Spread the drain over ElectricTime frames.
    auto* vfr = ksys::VFR::instance();
    const f32 discharge = sead::Mathf::clampMin(
        mElectricDischargeEnergy * (1.0f / f32(*mElectricTime_s / vfr->getFrameRate())), 1e-9f);

    chemical->updateEnergyDensity(discharge, energy_density, vfr->getDeltaFrame());
}

void ChemicalGiantArmorRoot::leave_() {
    GiantArmorRoot::leave_();
    mIsElectricDischargeActive = false;
    mElectricDischargeEnergy = 0.0f;
}

void ChemicalGiantArmorRoot::loadParams_() {
    GiantArmorRoot::loadParams_();
    getStaticParam(&mElectricTime_s, "ElectricTime");
    getStaticParam(&mElectricDamageScale_s, "ElectricDamageScale");
}

}  // namespace uking::ai
