#pragma once

#include "Game/Actor/actMessageSender.h"

namespace uking {

class MessageSenderBombRegisterMaybe : public act::MessageSender {
public:
    explicit MessageSenderBombRegisterMaybe(ksys::MessageTransceiverBase* transceiver)
        : act::MessageSender(transceiver, 0x800003c) {}

    void* getUserData() override { return &mUserData; }

    // 0x18
    void* mUserData = nullptr;
};
KSYS_CHECK_SIZE_NX150(MessageSenderBombRegisterMaybe, 0x20);

}  // namespace uking
