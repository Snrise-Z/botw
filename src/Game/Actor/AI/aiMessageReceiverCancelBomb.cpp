#define MESSAGE_RECEIVER_CANCEL_BOMB_EMIT_OUT_OF_LINE_DTOR
#include "Game/Actor/AI/aiMessageReceiverCancelBomb.h"

#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

MessageReceiverCancelBomb::~MessageReceiverCancelBomb() = default;

bool MessageReceiverCancelBomb::receive(const ksys::Message& message) {
    if (message.getType().value != cMessageType)
        return false;

    mReceived = true;
    mSource = message.getSource();
    return true;
}

}  // namespace uking::ai
