#pragma once

#include <nn/font/font_Util.h>
#include <nn/util/util_IntrusiveList.h>
#include "KingSystem/Framework/frmMessageReceivingStateMachine.h"
#include "KingSystem/System/UI/euiControlBase.h"
#include "KingSystem/Utils/Thread/MessageReceiverAdapter.h"
#include "KingSystem/Utils/Thread/MessageTransceiverBase.h"
#include "KingSystem/Utils/Thread/MessageTransceiverCommon.h"
#include "KingSystem/Utils/Types.h"

namespace eui {
class AnimButton;
class Animator;
class ButtonGroup;
}  // namespace eui

namespace ksys::ui {

class ScreenBase;

/// Base class of the interactive UI controls ("parts") used by screens.
class Control : public eui::ControlBase {
public:
    NN_RUNTIME_TYPEINFO(eui::ControlBase)

    explicit Control(eui::LayoutEx* owner);
    ~Control() override = default;

    /// Initializes the control's animators and owner screen from its layout.
    void init(eui::LayoutEx* owner);

    /// Looks up the button with the given tag in the owner screen's button group.
    eui::AnimButton* findButtonByTag(s32 tag);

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

    /// The state assigned to the control by the screen that owns it.
    s32 getState() const { return mState; }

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

        /// Directly installs @a state as the current state of the control's state machine.
        void setInitialState(frm::StateBase* state) { mStateMachine.setInitialState(state); }

        /// Returns the current state of the control's state machine.
        frm::StateBase* getState() { return mStateMachine.getState(); }

        // Written out rather than using deregisterReceiver() so that the compiler schedules the
        // dispatcher call exactly like the original.
        ~MessageTransceiver() override { getDispatcher()->deregisterTransceiver(mAdapter); }

    private:
        frm::MessageReceivingStateMachine<Control> mStateMachine;  // 0x18
        MessageReceiverAdapter mAdapter;                           // 0x90
    };

protected:
    nn::util::IntrusiveListNode mListNode;   // 0x28
    MessageTransceiver mMessageTransceiver;  // 0x38

    /// Bitfield of the animation phases that have already played; the open/close start/end
    /// handlers set bits 1, 2, 4 and 8.
    u8 mAnimFlags;  // 0x100

    /// The state assigned to the control by the screen that owns it.
    s32 mState;  // 0x104

    bool mIsActive;     // 0x108
    bool mIsAnimating;  // 0x109
    u8 _10a[6];         // 0x10a

    /// The layout's open/close animators, cached when the control is set up.
    eui::Animator* mAnimatorIn;   // 0x110
    eui::Animator* mAnimatorOut;  // 0x118
    ScreenBase* mScreen;          // 0x120
};
KSYS_CHECK_SIZE_NX150(Control, 0x128);

/// The default "init" state shared by the state machines of the controls. It does nothing.
extern ksys::frm::State<Control> sStateInit;

}  // namespace ksys::ui
