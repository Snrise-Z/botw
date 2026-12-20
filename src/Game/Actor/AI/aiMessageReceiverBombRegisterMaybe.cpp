#define MESSAGE_RECEIVER_BOMB_REGISTER_MAYBE_EMIT_OUT_OF_LINE_DTOR
#include "Game/Actor/AI/aiMessageReceiverBombRegisterMaybe.h"

#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

MessageReceiverBombRegisterMaybe::~MessageReceiverBombRegisterMaybe() = default;

bool MessageReceiverBombRegisterMaybe::receive(const ksys::Message& message) {
    if (message.getType().value != cMessageType)
        return false;

    auto* payload = static_cast<void**>(message.getUserData());
    if (!payload)
        return false;

    mUserData = *payload;
    mReceived = true;
    mSource = message.getSource();
    return true;
}

}  // namespace uking::ai
