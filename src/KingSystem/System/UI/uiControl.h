#pragma once

#include "KingSystem/Framework/frmMessageReceivingStateMachine.h"
#include "KingSystem/System/UI/euiControlBase.h"
#include "KingSystem/Utils/Thread/MessageReceiverAdapter.h"
#include "KingSystem/Utils/Thread/MessageTransceiverBase.h"
#include "KingSystem/Utils/Thread/MessageTransceiverCommon.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::ui {

class ScreenBaseEx;

/// Base class of the uking::ui parts.
class Control : public eui::ControlBase {
public:
    class MessageTransceiver : public MessageTransceiverBase,
                               public frm::MessageReceivingStateMachine<Control> {
    public:
        explicit MessageTransceiver(Control* owner)
            : frm::MessageReceivingStateMachine<Control>(owner),
              mAdapter(static_cast<MessageReceiver*>(this)) {
            registerReceiver(mAdapter);
        }

        MessageReceiverEx* getReceiver() override { return &mAdapter; }

        ~MessageTransceiver() override { deregisterReceiver(mAdapter); }

    private:
        MessageReceiverAdapter mAdapter;  // 0x90
    };

    Control();

private:
    u8 _28[0x10];                                       // 0x28
    MessageTransceiver mMessageTransceiver;             // 0x38
    u8 _d8[0x128 - 0x38 - sizeof(MessageTransceiver)];  // 0xd8
};
KSYS_CHECK_SIZE_NX150(Control, 0x128);

}  // namespace ksys::ui
