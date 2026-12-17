#include "Game/Actor/Action/actionSetChemicalWeaponPower.h"

#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/Profiles/actWeaponBase.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/XLink/xlinkSearchAndEmit.h"

namespace uking::action {

namespace {
// XLink property and event used to drive the chemical weapon's power effects.
constexpr u32 cXLinkPropertyChemicalPower = 27;
constexpr s32 cXLinkEventChemicalPower = 28;
}  // namespace

SetChemicalWeaponPower::SetChemicalWeaponPower(const InitArg& arg) : ksys::act::ai::Action(arg) {}

SetChemicalWeaponPower::~SetChemicalWeaponPower() = default;

bool SetChemicalWeaponPower::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void SetChemicalWeaponPower::enter_(ksys::act::ai::InlineParamPack* params) {
    mChargeState = -1;
    mFlags.set(Flag::Changeable);
}

void SetChemicalWeaponPower::leave_() {
    ksys::act::ai::Action::leave_();
}

void SetChemicalWeaponPower::loadParams_() {}

void SetChemicalWeaponPower::calc_() {
    ksys::act::ai::Action::calc_();
}

void SetChemicalWeaponPower::updateChargeASForPower(float power) {
    auto* actor = mActor;
    if (!sead::IsDerivedFrom<ksys::act::WeaponBase>(actor))
        return;

    auto* as_list = actor->getASList();
    if (!as_list)
        return;

    if (power >= 1.0f) {
        if (mChargeState == 1)
            return;

        if (as_list->hasAS("ChemFull")) {
            as_list->startAnimationMaybe(-1.0f, -1.0f, "ChemFull", 0, 1, true);
            setFinished();
        }
        mChargeState = 1;
        return;
    }

    if (mChargeState != 0) {
        if (as_list->hasAS("ChemCharge"))
            as_list->startAnimationMaybe(-1.0f, -1.0f, "ChemCharge", 0, 1, true);
        mChargeState = 0;
    }

    as_list->setSequenceValue(0, 1, power);
}

void SetChemicalWeaponPower::setChemicalPowerEffect(f32 power, bool event_on) {
    mActor->setXLinkPropertyValue(cXLinkPropertyChemicalPower, power, false);
    mActor->xlinkEventOn(cXLinkEventChemicalPower, event_on, false);
}

void SetChemicalWeaponPower::emitChargeLoopEvent(bool event_on) {
    if (event_on)
        ksys::xlink::flyingObjectEmitXlink(mActor, "ChemSwordChargeLoop",
                                           ksys::xlink::SearchType::SLink, nullptr);
}

}  // namespace uking::action
