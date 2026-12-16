#pragma once

#include "KingSystem/Utils/Types.h"

namespace ksys {
class MessageTransceiverBase;
}  // namespace ksys

namespace uking {

class DebugBoardTransceiverRef2;

/// Holds the transceiver that was registered with debug board broker 2. Destroying the ref
/// deregisters the transceiver.
class DebugBoardBroker2TransceiverRef {
public:
    DebugBoardBroker2TransceiverRef();
    virtual ~DebugBoardBroker2TransceiverRef();

private:
    ksys::MessageTransceiverBase* mTransceiver;  // 0x08
};
KSYS_CHECK_SIZE_NX150(DebugBoardBroker2TransceiverRef, 0x10);

/// Registers the transceiver held by @a transceiver with debug board broker 2 and stores it in
/// @a ref. Returns whether a transceiver was registered.
bool registerTransceiverToDebugBoardBroker2(DebugBoardBroker2TransceiverRef& ref,
                                            const DebugBoardTransceiverRef2& transceiver);

}  // namespace uking
