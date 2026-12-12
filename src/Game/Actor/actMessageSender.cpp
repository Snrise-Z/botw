#include "Game/Actor/actMessageSender.h"

#include "Game/Actor/actMessageSenderDetonateSwallowedBomb.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Thread/MessageTransceiverBase.h"

namespace uking::act {

bool MessageSender::sendMessageToProcLink(ksys::act::BaseProcLink* link, bool ack) {
    ksys::act::ActorLinkConstDataAccess access;
    ksys::act::acquireActor(link, &access);

    const ksys::MesTransceiverId* id = access.getMessageTransceiverId();

    mField_14 = false;
    if (!mTransceiver)
        return false;

    return mTransceiver->sendMessage(*id, mMessageType, getUserData(), ack);
}

}  // namespace uking::act
