#include "Game/Actor/Horse/Action/actionHorseKickBackAction.h"

#include "Game/Actor/actRideableBase.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

HorseKickBackAction::HorseKickBackAction(const InitArg& arg) : ksys::act::ai::Action(arg) {}

HorseKickBackAction::~HorseKickBackAction() = default;

bool HorseKickBackAction::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

// NON_MATCHING: the compiler keeps the flag bit index in a stack temporary and builds the mask
// with a variable shift, where our build folds the constant mask directly; the bits set and the AS
// request are identical.
void HorseKickBackAction::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* rideable = mActor->getRideableUnchecked();
    if (!rideable) {
        setFailed();
        return;
    }

    auto* as_list = mActor->getASList();
    as_list->setObjectValue(1, 0, 0.0f);
    as_list->setObjectValue(2, 0, 1.0f);

    mRequestFlags.set(RequestFlag::GearChangePending);
    if (rideable->mASController.requestAS(mASName_s, false))
        mRequestFlags.set(RequestFlag::ASRequestSucceeded);
    else
        mRequestFlags.reset(RequestFlag::ASRequestSucceeded);
}

void HorseKickBackAction::leave_() {
    ksys::act::ai::Action::leave_();
}

void HorseKickBackAction::loadParams_() {
    getStaticParam(&mSucceedGear_s, "SucceedGear");
    getStaticParam(&mASName_s, "ASName");
}

// NON_MATCHING: same flag-mask construction difference as enter_; the condition, the gear change
// and the calls are identical.
void HorseKickBackAction::calc_() {
    auto* as_list = mActor->getASList();
    auto* rideable = mActor->getRideableUnchecked();

    // Change the gear when the success animation could not be requested.
    const auto pending_or_succeeded = static_cast<u8>(RequestFlag::GearChangePending) |
                                      static_cast<u8>(RequestFlag::ASRequestSucceeded);
    if ((~mRequestFlags.getDirect() & pending_or_succeeded) != 0) {
        if (as_list->isASFinished(0, 0)) {
            if (rideable && *mSucceedGear_s >= 0) {
                setAnimalGear(rideable, 0, *mSucceedGear_s);
                as_list->setObjectValue(10, 0, static_cast<f32>(*mSucceedGear_s));
            }
            as_list->resetSequence(0, 0, true);
            setFinished();
        }
    }

    if (as_list->invokeSequenceCallback(0x47, nullptr, 0, 0, &ksys::as::getASEventForFirstSlot, 0,
                                        true))
        setFinished();

    if (auto* cc = mActor->getCharacterController())
        updateAnimalMotionFromAS(rideable, as_list, cc);

    mRequestFlags.reset(RequestFlag::GearChangePending);
}

}  // namespace uking::action
