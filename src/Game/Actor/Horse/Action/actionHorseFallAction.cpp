#include "Game/Actor/Horse/Action/actionHorseFallAction.h"

#include "Game/Actor/actRideable.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

HorseFallAction::HorseFallAction(const InitArg& arg) : ksys::act::ai::Action(arg) {}

HorseFallAction::~HorseFallAction() = default;

bool HorseFallAction::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void HorseFallAction::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* rideable = mActor->getRideableUnchecked();
    if (!rideable) {
        setFailed();
        return;
    }

    rideable->mASController.requestAS(uking::act::cASNameRideableFall, false);

    if (sead::IsDerivedFrom<uking::act::Rideable>(rideable)) {
        disableRideAttentionClients(&rideable->mProcLink);
        rideable->mProcLink.mRideState = 0x200;
    }
}

void HorseFallAction::leave_() {
    mActor->getASList()->resetSequence(0, 0, true);

    auto* rideable = mActor->getRideable();
    if (rideable) {
        enableRideAttentionClients(&rideable->mProcLink);
        rideable->mProcLink.mRideState &= ~0x200u;
    }
}

void HorseFallAction::loadParams_() {}

void HorseFallAction::calc_() {
    if (auto* controller = mActor->getCharacterController()) {
        if (controller->isOnGround())
            setFinished();
    }
}

}  // namespace uking::action
