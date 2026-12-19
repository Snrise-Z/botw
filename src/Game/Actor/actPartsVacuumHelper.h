#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>

#include "Game/Actor/System/actMessageSenderLifted.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys {
class MessageAck;
}

namespace ksys::act {
class Actor;
}

namespace uking::act {

/// Keeps track of the parts actor that a multi-vacuum action is pulling in: the helper asks the
/// parts actor to be lifted and puts it to sleep once the request has been acknowledged.
class PartsVacuumHelper {
public:
    /// Values of #mState.
    enum class State : s32 {
        /// No request is in flight, so the parts actor the key points to can be inspected.
        Idle = 0,
        /// The parts actor was asked to be lifted; its answer has not been handled yet.
        Requested = 1,
        /// The parts actor accepted the request and was put to sleep.
        Asleep = 2,
        /// The request could not be sent or was rejected; the target link has been reset.
        Failed = 3,
    };

    /// Sets the helper up for @a actor.
    /// The body (0x710073e2f0) has not been decompiled yet; only its signature is known.
    explicit PartsVacuumHelper(ksys::act::Actor* actor);
    /// Releases the parts actor the helper holds and tears the message sender down.
    /// The body (0x710073e3bc) has not been decompiled yet; only its signature is known.
    ~PartsVacuumHelper();

    /// Points the helper at the parts actor named @a key and registers that parts actor in
    /// @a actor's parts list.
    /// The body (0x710073e45c) has not been decompiled yet; only its signature is known.
    bool setKey(sead::Heap* heap, const sead::SafeString& key);

    /// Returns whether the parts actor the key points to does not exist yet.
    /// The body (0x710073e4c4) has not been decompiled yet; only its signature is known.
    bool isActorMissing();

    /// Returns whether the parts actor that was asked to be lifted is sleeping.
    /// The body (0x710073e50c) has not been decompiled yet; only its signature is known.
    bool isActorSleeping();

    /// Sends the "lifted" message to @a link and remembers it as the helper's target.
    /// The body (0x710073e580) has not been decompiled yet; only its signature is known.
    void start(ksys::act::BaseProcLink* link);

    /// Handles an acknowledgement for the "lifted" message the helper sent.
    /// The body (0x710073e5e0) has not been decompiled yet; only its signature is known.
    bool handleAck(const ksys::MessageAck& ack);

    // 0x00: the actor that owns the multi-vacuum action
    ksys::act::Actor* mActor;
    // 0x08: tells nearby actors that the parts actor has been lifted
    MessageSenderLifted mSender;
    // 0x38: link to the parts actor that was asked to be lifted
    ksys::act::BaseProcLink mTargetLink;
    // 0x48: key of the parts actor that is being pulled in ("Vacuum%d")
    sead::SafeString mKey;
    // 0x58
    State mState;
};
KSYS_CHECK_SIZE_NX150(PartsVacuumHelper, 0x60);

}  // namespace uking::act
