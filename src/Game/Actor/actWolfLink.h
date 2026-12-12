#pragma once

#include "Game/Actor/actEnemy.h"
#include "Game/Actor/actMessageSender.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::act {

class WolfLink : public Enemy {
    SEAD_RTTI_OVERRIDE(WolfLink, Enemy)

public:
    /// Sends a message that tells an actor to start targeting Wolf Link.
    class SetTargetMessageSender : public MessageSender {
    public:
        explicit SetTargetMessageSender(ksys::act::Actor& actor)
            : MessageSender(&actor.getMessageTransceiver(), cMessageType) {}

        void* getUserData() override;

    private:
        static constexpr u32 cMessageType = 0x080000af;
    };

    /// Sends a message that tells an actor to stop targeting Wolf Link.
    class ClearTargetMessageSender : public MessageSender {
    public:
        explicit ClearTargetMessageSender(ksys::act::Actor& actor)
            : MessageSender(&actor.getMessageTransceiver(), cMessageType) {}

        void* getUserData() override;

    private:
        static constexpr u32 cMessageType = 0x080000b0;
    };
};

KSYS_CHECK_SIZE_NX150(WolfLink::SetTargetMessageSender, 0x18);
KSYS_CHECK_SIZE_NX150(WolfLink::ClearTargetMessageSender, 0x18);

}  // namespace uking::act
