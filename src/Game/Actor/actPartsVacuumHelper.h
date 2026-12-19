#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>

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
///
/// constructPartsVacuumHelper builds the sender, the links and the key in place and
/// destructPartsVacuumHelper tears them down again, so the struct itself only reserves storage
/// for them. Its constructor and destructor just delegate to those functions, so that an action
/// can hold the helper as a member and have it built during member initialisation, as in the
/// original.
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

    explicit PartsVacuumHelper(ksys::act::Actor* actor);
    ~PartsVacuumHelper();

    // 0x00: the actor that owns the multi-vacuum action
    ksys::act::Actor* mActor;
    // 0x08: the sender that tells nearby actors that the parts actor has been lifted, a
    // MessageSenderLifted
    u8 mSenderStorage[0x30];
    // 0x38: link to the parts actor that was asked to be lifted, a ksys::act::BaseProcLink
    u8 mTargetLinkStorage[0x10];
    // 0x48: key of the parts actor that is being pulled in ("Vacuum%d"), a sead::SafeString
    u8 mKeyStorage[0x10];
    // 0x58
    State mState;
};
KSYS_CHECK_SIZE_NX150(PartsVacuumHelper, 0x60);

/// Builds @a helper in place for @a actor. The body (0x710073e2f0) has not been decompiled yet;
/// only its signature is known.
void constructPartsVacuumHelper(PartsVacuumHelper* helper, ksys::act::Actor* actor);

/// Tears @a helper down again. The body (0x710073e3bc) has not been decompiled yet; only its
/// signature is known.
void destructPartsVacuumHelper(PartsVacuumHelper* helper);

/// Points @a helper at the parts actor named @a key and registers that parts actor in the
/// action's actor parts list.
/// The body (0x710073e45c) has not been decompiled yet; only its signature is known.
bool setPartsVacuumHelperKey(PartsVacuumHelper* helper, sead::Heap* heap,
                             const sead::SafeString& key);

/// Returns whether the parts actor @a helper points at does not exist yet.
/// The body (0x710073e4c4) has not been decompiled yet; only its signature is known.
bool isPartsVacuumActorMissing(PartsVacuumHelper* helper);

/// Returns whether the parts actor that @a helper asked to be lifted is sleeping.
/// The body (0x710073e50c) has not been decompiled yet; only its signature is known.
bool isPartsVacuumActorSleeping(PartsVacuumHelper* helper);

/// Sends the "lifted" message to @a link and remembers it as @a helper's target.
/// The body (0x710073e580) has not been decompiled yet; only its signature is known.
void startPartsVacuumHelper(PartsVacuumHelper* helper, ksys::act::BaseProcLink* link);

/// Handles an acknowledgement for the "lifted" message @a helper sent.
/// The body (0x710073e5e0) has not been decompiled yet; only its signature is known.
bool handlePartsVacuumAck(PartsVacuumHelper* helper, const ksys::MessageAck& ack);

inline PartsVacuumHelper::PartsVacuumHelper(ksys::act::Actor* actor) {
    constructPartsVacuumHelper(this, actor);
}

inline PartsVacuumHelper::~PartsVacuumHelper() {
    destructPartsVacuumHelper(this);
}

}  // namespace uking::act
