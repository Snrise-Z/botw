#pragma once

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

}  // namespace uking
