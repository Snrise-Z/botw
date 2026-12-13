#pragma once

#include <heap/seadDisposer.h>
#include "KingSystem/Utils/Thread/MessageBroker.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class MessageTransceiverBase;
}  // namespace ksys

namespace uking {

/// A short-lived wrapper around a message transceiver that is passed to
/// registerTransceiverToDebugBoardBroker1(). Destroying it does not deregister the transceiver.
class DebugBoardTransceiverRef {
public:
    explicit DebugBoardTransceiverRef(ksys::MessageTransceiverBase& transceiver)
        : mTransceiver(&transceiver) {}
    virtual ~DebugBoardTransceiverRef() = default;

private:
    ksys::MessageTransceiverBase* mTransceiver;  // 0x08
};

/// Holds the transceiver that was registered with debug board broker 1. Destroying the ref
/// deregisters the transceiver.
class DebugBoardBroker1TransceiverRef {
public:
    DebugBoardBroker1TransceiverRef();
    virtual ~DebugBoardBroker1TransceiverRef();

private:
    ksys::MessageTransceiverBase* mTransceiver;  // 0x08
};
KSYS_CHECK_SIZE_NX150(DebugBoardBroker1TransceiverRef, 0x10);

/// Registers the transceiver held by @a transceiver with debug board broker 1 and stores it in
/// @a ref. Returns whether a transceiver was registered.
bool registerTransceiverToDebugBoardBroker1(DebugBoardBroker1TransceiverRef& ref,
                                            const DebugBoardTransceiverRef& transceiver);

// TODO: incomplete. Only the singleton machinery is decompiled so far.
class DebugBoardMgr : public ksys::IMessageBroker {
    // 0x08: vtable of a second, not yet decompiled polymorphic base.
    u8 _8[8];
    SEAD_SINGLETON_DISPOSER(DebugBoardMgr)

    DebugBoardMgr();
    virtual ~DebugBoardMgr();

public:
    // Declared so the class is concrete; both are still undecompiled.
    void setId(const SetIdArg& arg) override;
    ksys::IMessageBrokerRegister* getRegister() override;

    bool hasLoadingScreenStarted();

private:
    // The rest of the class layout has not been decompiled yet.
    u8 _30[0x4548];
};
KSYS_CHECK_SIZE_NX150(DebugBoardMgr, 0x4578);

}  // namespace uking
