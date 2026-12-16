#pragma once

#include "KingSystem/Utils/Types.h"

namespace ksys {
class MessageTransceiverBase;
}  // namespace ksys

namespace uking {

class DebugBoardTransceiverRef3;

/// Holds the transceiver that was registered with debug board broker 3. Destroying the ref
/// deregisters the transceiver.
class DebugBoardBroker3TransceiverRef {
public:
    DebugBoardBroker3TransceiverRef();
    virtual ~DebugBoardBroker3TransceiverRef();

private:
    ksys::MessageTransceiverBase* mTransceiver;  // 0x08
};
KSYS_CHECK_SIZE_NX150(DebugBoardBroker3TransceiverRef, 0x10);

/// Registers the transceiver held by @a transceiver with debug board broker 3 and stores it in
/// @a ref. Returns whether a transceiver was registered.
bool registerTransceiverToDebugBoardBroker3(DebugBoardBroker3TransceiverRef& ref,
                                            const DebugBoardTransceiverRef3& transceiver);

}  // namespace uking
