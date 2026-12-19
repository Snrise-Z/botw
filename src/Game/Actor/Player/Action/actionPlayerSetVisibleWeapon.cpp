#include "Game/Actor/Player/Action/actionPlayerSetVisibleWeapon.h"

#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorWeapons.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::action {

namespace {

/// Message types the weapon actors of the player handle to become visible or invisible.
constexpr u32 cHideWeaponMessageType = 0x03000001;
constexpr u32 cShowWeaponMessageType = 0x03000002;

/// The player has a weapon slot for the sword, the shield and the bow.
constexpr s32 cNumWeaponSlotsToToggle = 3;

}  // namespace

PlayerSetVisibleWeapon::PlayerSetVisibleWeapon(const InitArg& arg)
    : PlayerAction(arg),
      mMessageTransceiver(mActor ? static_cast<ksys::MessageTransceiverTxOnly::IHandler*>(mActor) :
                                   nullptr) {}

PlayerSetVisibleWeapon::~PlayerSetVisibleWeapon() = default;

bool PlayerSetVisibleWeapon::init_(sead::Heap* heap) {
    return PlayerAction::init_(heap);
}

// NON_MATCHING: the local that holds the message type is addressed through the frame pointer
// instead of the stack pointer; every instruction, call and store is otherwise the same.
bool PlayerSetVisibleWeapon::oneShot_() {
    if (!mActor)
        return false;

    auto* weapons = mActor->getWeapons();
    if (!weapons)
        return false;

    ksys::act::ActorLinkConstDataAccess accessor;
    for (s32 i = 0; i < cNumWeaponSlotsToToggle; ++i) {
        ksys::act::BaseProcLink& link = weapons->getProcLink(i);
        if (link.hasProc())
            ksys::act::acquireActor(&link, &accessor);
        if (!accessor.getProc())
            continue;

        if (*mSetVisible_d) {
            mMessageTransceiver.sendMessage(*accessor.getMessageTransceiverId(),
                                            ksys::MessageType(cShowWeaponMessageType), nullptr,
                                            false);
        } else {
            mMessageTransceiver.sendMessage(*accessor.getMessageTransceiverId(),
                                            ksys::MessageType(cHideWeaponMessageType), nullptr,
                                            false);
        }
    }

    return true;
}

void PlayerSetVisibleWeapon::loadParams_() {
    getDynamicParam(&mSetVisible_d, "SetVisible");
}

}  // namespace uking::action
