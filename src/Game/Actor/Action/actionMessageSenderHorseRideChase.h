#pragma once

#include <thread/seadCriticalSection.h>
#include "Game/Actor/actMessageSender.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

/// Sends the horse the enemy it should chase and at what distance to keep it.
class MessageSenderHorseRideChase : public act::MessageSender {
public:
    /// Payload shared with the receiving thread: the target is only valid while the critical
    /// section is held.
    struct Data {
        // 0x00
        sead::CriticalSection mCriticalSection;
        // 0x40
        ksys::act::BaseProcLink mTargetLink;
        // 0x50
        f32 mKeepDistance = 0;
    };

    explicit MessageSenderHorseRideChase(ksys::act::Actor& actor)
        : act::MessageSender(&actor.getMessageTransceiver(), cMessageType) {}

    ~MessageSenderHorseRideChase() override;

    void* getUserData() override { return &mData; }

    // 0x18
    Data mData;

private:
    static constexpr u32 cMessageType = 0x03800008;
};
KSYS_CHECK_SIZE_NX150(MessageSenderHorseRideChase, 0x70);

// The destructor is defined in the header so that clang can inline it into the destructors of the
// classes that embed or derive from this one, like in the original. The translation unit that owns
// the vtable expands it out of line so the standalone complete-object destructor is still emitted.
#ifndef MESSAGE_SENDER_HORSE_RIDE_CHASE_EMIT_OUT_OF_LINE_DTOR
inline MessageSenderHorseRideChase::~MessageSenderHorseRideChase() = default;
#endif

}  // namespace uking::action
