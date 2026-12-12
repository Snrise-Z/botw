#pragma once

#include "Game/Actor/System/actMessageReceiverLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

class MessageReceiverDamageField : public MessageReceiverLink {
public:
    ~MessageReceiverDamageField() override;
    int receive(const ksys::Message& message) override;

private:
    struct Payload {
        /* 0x00 */ u32 value;
    };

    /* 0x34 */ u32 mValue;
};
KSYS_CHECK_SIZE_NX150(MessageReceiverDamageField, 0x38);

}  // namespace uking::act
