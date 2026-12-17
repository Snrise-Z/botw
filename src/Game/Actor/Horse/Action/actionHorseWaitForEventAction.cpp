#include "Game/Actor/Horse/Action/actionHorseWaitForEventAction.h"

#include "Game/Actor/actRideableBase.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

HorseWaitForEventAction::HorseWaitForEventAction(const InitArg& arg) : ksys::act::ai::Action(arg) {}

HorseWaitForEventAction::~HorseWaitForEventAction() = default;

bool HorseWaitForEventAction::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

// NON_MATCHING: the argument moves for the second startAnimationMaybe call are scheduled in a
// different order; the moves are independent, so the behaviour is identical. Codegen only.
void HorseWaitForEventAction::enter_(ksys::act::ai::InlineParamPack* params) {
    // When the horse does not have to cue, the action may only be entered when an animation is
    // currently playing.
    if (!*mHasToCue_d) {
        if (mActor->getASList()->getCurrentASName(0, 0) == sead::SafeString::cEmptyString)
            return;
    }

    resetDisabledASKeysMaybe();

    auto* rideable = mActor->getRideableUnchecked();
    if (*mHasToCue_d && *mIsNoMorph_d) {
        mActor->getASList()->resetSequence(0, 0, true);
        mActor->getASList()->startAnimationMaybe(0.0f, -1.0f, sead::SafeString::cEmptyString, 0, 0,
                                                 true);
        if (!rideable)
            return;
    } else {
        auto* as_list = mActor->getASList();
        if (!rideable) {
            as_list->startAnimationMaybe(-1.0f, -1.0f, sead::SafeString::cEmptyString, 0, 0, true);
            return;
        }
        as_list->playAS(sead::SafeString::cEmptyString, 0, 0, 0, rideable->getGearSlotMaybe());
    }

    rideable->mASController.clearRequestedAS(false);
    rideable->resetASAndMotion();
}

// NON_MATCHING: the flag and value argument moves for the last setObjectValue call are scheduled
// in a different order; the moves are independent, so the behaviour is identical. Codegen only.
void HorseWaitForEventAction::resetDisabledASKeysMaybe() {
    auto* as_list = mActor->getASList();
    if (!*mIsAngryEnable_d)
        as_list->setObjectValue(0xe, 0, 0.0f);
    if (!*mIsEatEnable_d)
        as_list->setObjectStateFlag(0x42, 0x3, false, 0);
    if (!*mIsLoveEnable_d)
        as_list->setObjectStateFlag(0x42, 0xc, false, 0);
    as_list->setObjectValue(1, 0, 0.0f);
    as_list->setObjectValue(2, 0, 0.0f);
    as_list->setObjectValue(9, 0, 0.0f);
}

void HorseWaitForEventAction::leave_() {
    ksys::act::ai::Action::leave_();
}

void HorseWaitForEventAction::loadParams_() {
    getDynamicParam(&mIsAngryEnable_d, "IsAngryEnable");
    getDynamicParam(&mIsEatEnable_d, "IsEatEnable");
    getDynamicParam(&mIsLoveEnable_d, "IsLoveEnable");
    getDynamicParam(&mHasToCue_d, "HasToCue");
    getDynamicParam(&mIsNoMorph_d, "IsNoMorph");
}

void HorseWaitForEventAction::calc_() {
    resetDisabledASKeysMaybe();

    auto* rideable = mActor->getRideableUnchecked();
    auto* as_list = mActor->getASList();
    if (auto* cc = mActor->getCharacterController())
        updateAnimalMotionFromAS(rideable, as_list, cc);
}

}  // namespace uking::action
