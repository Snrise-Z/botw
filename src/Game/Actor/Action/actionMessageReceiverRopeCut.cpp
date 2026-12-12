#include "Game/Actor/Action/actionMessageReceiverRopeCut.h"

namespace uking::action {

int MessageReceiverRopeCut::receive(const ksys::Message& message) {
    if (message.getType().value != cMessageType)
        return false;

    mReceived = true;
    mSource = message.getSource();
    return true;
}

void MessageReceiverRopeCut::resetPayload() {}

}  // namespace uking::action
