#pragma once

#include <atomic>
#include <basis/seadTypes.h>
#include <thread/seadAtomic.h>
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Thread/MessageTransceiverId.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class Message;
}

namespace uking::act {

/// A non-recursive spin lock that protects a small amount of data shared between an actor and
/// the message receiver that reads it.
class SpinLock {
public:
    void lock() {
        while (mValue.load() == 1) {
        }
        while (!mValue.compareExchange(0, 1)) {
        }
    }

    void unlock() {
        std::atomic_thread_fence(std::memory_order_seq_cst);
        while (!mValue.compareExchange(1, 0)) {
        }
    }

private:
    /* 0x0 */ sead::Atomic<s32> mValue = 0;
};
KSYS_CHECK_SIZE_NX150(SpinLock, 0x04);

/// Base class for small objects that receive a single, specific message type sent by an actor.
///
/// The payload of the message is copied into member variables by receive(). The link stored
/// here is the actor that the payload refers to, and the source is the message's sender.
class MessageReceiverLink {
public:
    virtual ~MessageReceiverLink() = default;

    /// Copies the message's payload into this object.
    /// @return true if the message was handled.
    virtual int receive(const ksys::Message& message) = 0;

    virtual void resetPayload() {}

protected:
    /* 0x08 */ ksys::act::BaseProcLink mLink;
    /* 0x18 */ ksys::MesTransceiverId mSource;
    /* 0x30 */ bool mReceived{};
    // A real field in the original that no decompiled code reads yet. Keeping it as a member
    // is required: without it the compiler reuses the base class's tail padding for derived
    // members, shifting them from 0x38 to 0x34.
    /* 0x34 */ u32 _34{};
};
KSYS_CHECK_SIZE_NX150(MessageReceiverLink, 0x38);

}  // namespace uking::act
