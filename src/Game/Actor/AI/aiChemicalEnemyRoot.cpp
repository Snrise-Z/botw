#include "Game/Actor/AI/aiChemicalEnemyRoot.h"

#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/AS/asSequence.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actChemical.h"

namespace uking::ai {

ChemicalEnemyRoot::ChemicalEnemyRoot(const InitArg& arg) : EnemyRoot(arg) {}

ChemicalEnemyRoot::~ChemicalEnemyRoot() {
    // The empty asm barrier stops the compiler from folding the destructor into a tail call to the
    // base destructor, keeping the vtable pointer store that the original destructor performs.
    asm("");
}

void ChemicalEnemyRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemyRoot::enter_(params);

    // Pass the static parameter on to the chemical element; the parameter is evaluated for each
    // branch, the lookup of the element is shared.
    if (*mIsElementNoHit_s) {
        if (auto* chemical = mActor->getChemicalStuff())
            chemical->setElementNoHit(true);
    } else if (auto* chemical = mActor->getChemicalStuff()) {
        chemical->setElementNoHit(false);
    }

    mIsColorASPlaying = false;
    mHasColorAS = !mColorASName_s.isEmpty();

    if (auto* as = mActor->getASList()) {
        as->applyPartialAnmBoneTargets();
        as->applyBasePartialAnmBoneTargets(true);
    }
}

void ChemicalEnemyRoot::calc_() {
    EnemyRoot::calc_();
    updateColorAS();

    if (!*mIsElementNoHit_s || !*mIsElectricWater_s)
        return;

    auto* chemical = mActor->getChemicalStuff();
    if (!chemical)
        return;

    if (chemical->mElementState == ksys::act::ElementState::Default) {
        if (!(chemical->mElementPowerFlags & ksys::act::ElementPowerFlag_PowerOff))
            chemical->setElementPowerEnabled(false);
    } else if (chemical->mElementPowerFlags & ksys::act::ElementPowerFlag_PowerOff) {
        chemical->setElementPowerEnabled(true);
    }

    // The element hits other actors unless bit 24 of the chemical's flags is set or the chemical
    // has no scale.
    if ((chemical->mFlags & 0x01000000) == 0 && chemical->mScale > 0.0f)
        chemical->setElementNoHit(false);
    else
        chemical->setElementNoHit(true);
}

bool ChemicalEnemyRoot::isColorASDepleted() const {
    if (!mActor)
        return false;

    auto* chemical = mActor->getChemicalStuff();
    if (!chemical)
        return false;

    if ((chemical->mMaterial->attribute.ref() & 0x108) != 0x108)
        return false;

    if (chemical->mElementFlags & ksys::act::ElementFlag_EnergyDisabled)
        return false;

    // The energy density has to be zero; the original negates it before checking that it lies
    // within +/- FLT_EPSILON.
    const f32 energy_density = 0.0f - chemical->mEnergyDensity;
    return energy_density >= -1.1920929e-07f && energy_density <= 1.1920929e-07f;
}

void ChemicalEnemyRoot::updateColorAS() {
    if (!mHasColorAS)
        return;

    if (mIsColorASPlaying && isColorASDepleted()) {
        if (auto* as = mActor->getASList()) {
            as->invokeSequenceFunction(0, 1, &ksys::as::Sequence::resetFrame, 0.0f);
            as->invokeSequenceFunction(0, 1, &ksys::as::Sequence::setRate, 0.0f);
        }
        mIsColorASPlaying = false;
        return;
    }

    if (mIsColorASPlaying)
        return;

    if (isColorASDepleted())
        return;

    if (auto* as = mActor->getASList())
        as->startAnimationMaybe(-1.0f, -1.0f, mColorASName_s.cstr(), 0, 1, true);
    mIsColorASPlaying = true;
}

void ChemicalEnemyRoot::loadParams_() {
    EnemyRoot::loadParams_();
    getStaticParam(&mIsElementNoHit_s, "IsElementNoHit");
    getStaticParam(&mIsElectricWater_s, "IsElectricWater");
    getStaticParam(&mColorASName_s, "ColorASName");
}

}  // namespace uking::ai
