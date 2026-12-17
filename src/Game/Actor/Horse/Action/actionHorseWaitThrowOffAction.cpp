#include "Game/Actor/Horse/Action/actionHorseWaitThrowOffAction.h"

#include "Game/Actor/actRideable.h"
#include "Game/Actor/actRideableBase.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

HorseWaitThrowOffAction::HorseWaitThrowOffAction(const InitArg& arg) : ksys::act::ai::Action(arg) {}

HorseWaitThrowOffAction::~HorseWaitThrowOffAction() = default;

bool HorseWaitThrowOffAction::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void HorseWaitThrowOffAction::enter_(ksys::act::ai::InlineParamPack* params) {
    if (*mSetRideAttentionInvalid_s) {
        if (auto* rideable = mActor->getRideable()) {
            disableRideAttentionClients(&rideable->mProcLink);
            rideable->mProcLink.mRideState = 0x200;
        }
    }

    if (mActor->getASList()->getCurrentASName(0, 0) == sead::SafeString::cEmptyString)
        setFinished();
}

void HorseWaitThrowOffAction::leave_() {
    if (*mSetRideAttentionInvalid_s) {
        if (auto* rideable = mActor->getRideable()) {
            enableRideAttentionClients(&rideable->mProcLink);
            rideable->mProcLink.mRideState &= ~0x200u;
        }
    }
}

void HorseWaitThrowOffAction::loadParams_() {
    getStaticParam(&mSucceedGear_s, "SucceedGear");
    getStaticParam(&mSetRideAttentionInvalid_s, "SetRideAttentionInvalid");
}

void HorseWaitThrowOffAction::calc_() {
    auto* as_list = mActor->getASList();
    auto* rideable = mActor->getRideableUnchecked();

    as_list->setObjectValue(1, 0, 0.0f);
    as_list->setObjectValue(2, 0, 0.0f);
    as_list->setObjectValue(9, 0, 0.0f);

    if (as_list->isASFinished(0, 0)) {
        if (rideable && *mSucceedGear_s >= 0) {
            uking::act::setAnimalGear(rideable, 0, *mSucceedGear_s);
            as_list->setObjectValue(10, 0, static_cast<f32>(*mSucceedGear_s));
        }
        as_list->resetSequence(0, 0, true);
        setFinished();
    }

    if (auto* cc = mActor->getCharacterController())
        updateAnimalMotionFromAS(rideable, as_list, cc);
}

}  // namespace uking::action
