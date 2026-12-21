#include "Game/Actor/Action/actionDoorOpenAndClose.h"

#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actBaseProc.h"

namespace uking::action {

DoorOpenAndClose::DoorOpenAndClose(const InitArg& arg) : ksys::act::ai::Action(arg) {}

DoorOpenAndClose::~DoorOpenAndClose() = default;

bool DoorOpenAndClose::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void DoorOpenAndClose::enter_(ksys::act::ai::InlineParamPack* params) {
    playAS(mDynASKey_d.cstr(), false, 0, 0, -1.0f);
}

void DoorOpenAndClose::leave_() {
    ksys::act::ai::Action::leave_();
}

void DoorOpenAndClose::loadParams_() {
    getDynamicParam(&mDynASKey_d, "DynASKey");
    getDynamicParam(&mDynOwner_d, "DynOwner");
}

void DoorOpenAndClose::calc_() {
    if (isFinishedAS(0, 0)) {
        setFinished();
        return;
    }

    if (!mDynOwner_d)
        return;

    auto* owner_actor = sead::DynamicCast<ksys::act::Actor>(mDynOwner_d->getProc(nullptr, nullptr));
    if (!owner_actor)
        return;

    // Release the player accessor before linking the animations.
    bool is_pushing_door;
    {
        ksys::act::ActorLinkConstDataAccess player_accessor;
        uking::act::PlayerInfo::getPlayerMaybe(&player_accessor);
        is_pushing_door = uking::act::PlayerBase::isDoorPushOpenActiveMaybe(player_accessor);
    }

    if (!is_pushing_door)
        return;

    // Link the animation to the owner's so that both doors play the same opening animation.
    auto* as_list = mActor->getASList();
    auto* owner_as_list = owner_actor->getASList();
    if (as_list && owner_as_list)
        ksys::as::linkSequences(as_list, owner_as_list, 0, 0, 0, 0);
}

}  // namespace uking::action
