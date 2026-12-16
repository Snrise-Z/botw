#include "Game/Actor/Action/actionSetOwnedHorseAS.h"

#include "Game/Actor/Horse/actHorseMgr.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::action {

namespace {
/// Asks the owned horse to play the action's AS.
/// TODO: give this message type a proper name once its receiver is decompiled.
constexpr u32 cSetHorseASMessage = 0x0380001b;
}  // namespace

SetOwnedHorseAS::SetOwnedHorseAS(const InitArg& arg) : ksys::act::ai::Action(arg) {}

SetOwnedHorseAS::~SetOwnedHorseAS() = default;

bool SetOwnedHorseAS::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

// NON_MATCHING: the compiler places the MessageType temporary in a different stack slot; the
// checks and calls are identical. Codegen only.
bool SetOwnedHorseAS::oneShot_() {
    auto* horse_mgr = act::HorseMgr::instance();
    if (!horse_mgr)
        return false;

    ksys::act::ActorLinkConstDataAccess accessor;
    if (!ksys::act::acquireActor(&horse_mgr->getOwnedHorseLink(), &accessor))
        return false;

    sendMessageMaybe(*accessor.getMessageTransceiverId(), ksys::MessageType(cSetHorseASMessage),
                     const_cast<char*>(mASName_d.cstr()));
    return true;
}

void SetOwnedHorseAS::loadParams_() {
    getDynamicParam(&mASName_d, "ASName");
}

}  // namespace uking::action
