#include "Game/Actor/Action/actionAnimalEatAction.h"

#include <math/seadMathCalcCommon.h>
#include "Game/Actor/actRideable.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::action {

AnimalEatAction::AnimalEatAction(const InitArg& arg) : ksys::act::ai::Action(arg) {}

AnimalEatAction::~AnimalEatAction() = default;

bool AnimalEatAction::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void AnimalEatAction::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* rideable = mActor->getRideableUnchecked();
    auto* list = mActor->getASList();
    if (!rideable || !list) {
        setFailed();
        return;
    }

    rideable->mGearType = 0;
    rideable->mGearCommand = 0;
    mActor->getASList()->setObjectValue(1, 0, 0.0f);
    mActor->getASList()->setObjectValue(2, 0, 0.0f);
    rideable->mASController.requestAS(act::cASNameRideableEat, false);
    mEatFlags.setDirect(sead::BitFlag8::makeMask(EatFlag(EatFlag::ASRequested)));
    mWaitTimer.value = mWaitTimer.previous_value = *mMinFramesPlayWaitAS_s;
}

void AnimalEatAction::leave_() {
    ksys::act::ai::Action::leave_();
}

void AnimalEatAction::loadParams_() {
    getStaticParam(&mMinFramesPlayWaitAS_s, "MinFramesPlayWaitAS");
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

// NON_MATCHING: The compiler uses separate stack slots for the bit indices and reverses
// the operands of several commutative flag operations.
void AnimalEatAction::calc_() {
    if (isFinished() || isFailed())
        return;
    auto* list = mActor->getASList();
    auto* rideable = mActor->getRideableUnchecked();
    if (!list || !rideable) {
        setFailed();
        return;
    }

    ksys::act::ActorLinkConstDataAccess target;
    const bool acquired = ksys::act::acquireActor(mTargetActor_d, &target);
    const bool eat = list->invokeSequenceCallback(0x38, nullptr, 0, 0,
                                                  &ksys::as::getASEventForFirstSlot, 0, true);
    if (acquired && eat) {
        mEatFlags.setBit(EatFlag(EatFlag::AteTarget));
        if (!applyEatEffect())
            setFailed();
        target.deleteExFadeOut(0xb);
    }

    const auto wait = [&] {
        mEatFlags.setBit(EatFlag(EatFlag::Waiting));
        act::playASByName(&rideable->mASController, act::cASNameRideableWait);
    };
    if (!acquired && mEatFlags.isOffBit(EatFlag(EatFlag::Waiting)) &&
        mEatFlags.isOffBit(EatFlag(EatFlag::AteTarget))) {
        wait();
    }

    if (mEatFlags.isOnBit(EatFlag(EatFlag::Waiting))) {
        if (mWaitTimer.value <= sead::Mathf::epsilon()) {
            if (mEatFlags.isOnBit(EatFlag(EatFlag::AteTarget)))
                setFinished();
            else
                setFailed();
        } else {
            mWaitTimer.update();
        }
    } else if (mEatFlags.isOffBit(EatFlag(EatFlag::ASRequested)) && list->isASFinished(0, 0)) {
        wait();
    }

    if (auto* controller = mActor->getCharacterController())
        act::updateAnimalMotionFromAS(rideable, list, controller);
    list->setObjectValue(1, 0, 0.0f);
    list->setObjectValue(2, 0, 0.0f);
    mEatFlags.resetBit(EatFlag(EatFlag::ASRequested));
}

bool AnimalEatAction::applyEatEffect() {
    return true;
}

}  // namespace uking::action
