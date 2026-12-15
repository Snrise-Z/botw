#pragma once

#include <container/seadListImpl.h>
#include <nn/font/font_Util.h>
#include "KingSystem/Framework/frmMessageReceivingStateMachine.h"
#include "KingSystem/System/UI/euiControlBase.h"
#include "KingSystem/Utils/Thread/MessageReceiverAdapter.h"
#include "KingSystem/Utils/Thread/MessageTransceiverBase.h"
#include "KingSystem/Utils/Thread/MessageTransceiverCommon.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::ui {

/// Base class of the interactive UI controls ("parts") used by screens.
class Control : public eui::ControlBase {
public:
    NN_RUNTIME_TYPEINFO(eui::ControlBase)

    explicit Control(eui::LayoutEx* owner);
    ~Control() override = default;

    /// Initializes the control's animators and owner screen from its layout.
    void init(eui::LayoutEx* owner);

    /// Requests that the control be opened. @return whether the request was accepted.
    virtual bool requestOpen(bool param);
    /// Requests that the control be closed. @return whether the request was accepted.
    virtual bool requestClose(bool param);

    /// Callbacks invoked by the control's owning screen. The base class does nothing.
    virtual void onSetupLayout(bool immediate);
    virtual void onSetupLayout2(bool immediate);
    virtual void onPostUpdate();
    virtual void onRefreshContents();
    virtual void onReleaseContents();
    virtual void onCursorSettled();
    virtual void onOpenStart();
    virtual void onOpenEnd();
    virtual void onCloseStart();
    virtual void onCloseEnd();

    /// Offset of the node that links this control into a screen's control list.
    static constexpr auto getListNodeOffset() { return offsetof(Control, mListNode); }

    class MessageTransceiver : public MessageTransceiverBase {
    public:
        explicit MessageTransceiver(Control* owner)
            : mStateMachine(owner), mAdapter(static_cast<MessageReceiver*>(&mStateMachine)) {
            registerReceiver(mAdapter);
        }

        MessageReceiverEx* getReceiver() override { return &mAdapter; }

        /// Runs the control's state machine.
        void run() { mStateMachine.run(); }

        /// Queues a state change on the control's state machine.
        void changeState(frm::StateBase* state) { mStateMachine.changeState(state); }

        // Written out rather than using deregisterReceiver() so that the compiler schedules the
        // dispatcher call exactly like the original.
        ~MessageTransceiver() override { getDispatcher()->deregisterTransceiver(mAdapter); }

    private:
        frm::MessageReceivingStateMachine<Control> mStateMachine;  // 0x18
        MessageReceiverAdapter mAdapter;                           // 0x90
    };

protected:
    sead::ListNode mListNode;                // 0x28
    MessageTransceiver mMessageTransceiver;  // 0x38

    u8 _100;  // 0x100

    /// The state assigned to the control by the screen that owns it.
    s32 mState;  // 0x104
    u16 _108;    // 0x108
    u8 _10a[6];  // 0x10a
    void* _110;  // 0x110
    u64 _118;    // 0x118
    u64 _120;    // 0x120
};
KSYS_CHECK_SIZE_NX150(Control, 0x128);

}  // namespace ksys::ui
