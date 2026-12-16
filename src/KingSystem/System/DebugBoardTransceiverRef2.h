#pragma once

namespace ksys {
class MessageTransceiverBase;
}  // namespace ksys

namespace uking {

/// A short-lived wrapper around a message transceiver that is passed to
/// registerTransceiverToDebugBoardBroker2().
class DebugBoardTransceiverRef2 {
public:
    explicit DebugBoardTransceiverRef2(ksys::MessageTransceiverBase& transceiver)
        : mTransceiver(&transceiver) {}
    virtual ~DebugBoardTransceiverRef2() = default;

private:
    ksys::MessageTransceiverBase* mTransceiver;  // 0x08
};

}  // namespace uking
