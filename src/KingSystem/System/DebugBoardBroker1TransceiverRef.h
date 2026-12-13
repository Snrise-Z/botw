#pragma once

#include "KingSystem/Utils/Types.h"

namespace ksys {
class MessageTransceiverBase;
}  // namespace ksys

namespace uking {

class DebugBoardTransceiverRef;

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

}  // namespace uking
