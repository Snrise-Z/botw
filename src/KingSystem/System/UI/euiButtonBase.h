#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>
#include <nn/util/util_IntrusiveList.h>
#include "KingSystem/System/UI/euiControlBase.h"
#include "KingSystem/Utils/Types.h"

namespace eui {

/// Base class of every interactive button.
class ButtonBase : public ControlBase {
public:
    /// State of the button's state machine.
    enum class State : u8 {
        Off = 0,
        OnStart = 1,
        OffStart = 2,
        On = 3,
        DownStart = 4,
        Down = 5,
        Cancel = 6,
    };

    /// Requests that can be queued for the button's state machine.
    enum class Request : u8 {
        On = 0,
        Off = 1,
        Down = 2,
        Cancel = 3,
    };

    enum Flag : u16 {
        Flag_On = 0x0001,
        Flag_Off = 0x0002,
        Flag_Down = 0x0004,
        Flag_Cancel = 0x0008,
        Flag_Active = 0x0010,
        Flag_DecisionButton = 0x0020,
        Flag_OnOffState = 0x0040,
        /// Set from the "RepeatOn" user data of the control source.
        Flag_RepeatOn = 0x0080,
        /// Set from the "NoTrigTouchOn" user data of the control source.
        Flag_NoTrigTouchOn = 0x0100,
        /// Set from the "DownWithTouchOn" user data of the control source.
        Flag_DownWithTouchOn = 0x0200,
        Flag_DragButton = 0x0400,
        /// Set by AnimButton.
        Flag_AnimButton = 0x2000,
        /// Set while the button is the box cursor's decided node.
        Flag_Decided = 0x4000,
    };

    ButtonBase();
    virtual ~ButtonBase();

    const char* getClassName() const override;
    NN_RUNTIME_TYPEINFO(ControlBase)

    virtual void Update(f32) override;
    virtual void On();
    virtual void Off();
    virtual void Down();
    virtual void Cancel();
    virtual void ForceOff();
    virtual void ForceOn();
    virtual void ForceDown();
    virtual void SetActive(bool active);

    /// Whether the button is currently active.
    bool IsActive() const { return (mFlags & Flag_Active) != 0; }
    /// Whether the button is currently held down (or is about to be).
    bool IsDowning() const;
    virtual bool ProcessOn();
    virtual bool ProcessOff();
    virtual bool ProcessDown();
    virtual bool ProcessCancel();
    virtual bool UpdateOn();
    virtual bool UpdateOff();
    virtual bool UpdateDown();
    virtual bool UpdateCancel();
    virtual void StartOn();
    virtual void StartOff();
    virtual void StartDown();
    virtual void StartCancel();
    virtual void FinishOn();
    virtual void FinishOff();
    virtual void FinishDown();
    virtual void FinishCancel();
    virtual void ChangeState(State state);
    virtual void ForceChangeState(State state);

    // Public so that the button lists owned by other classes can be declared.
    nn::util::IntrusiveListNode mLink;  // 0x28

public:
    State mState;  // 0x38
    /// Value that the screen forwards to its sound link user (an xlink2 property) when the
    /// button changes state.
    u8 mSoundProperty;  // 0x39

    u16 mFlags;  // 0x3a

protected:
    u8 mStateQueue[4];  // 0x3c

public:
    s32 mStateQueueSize;  // 0x40

    /// Tag that identifies the button, set from the control source.
    s32 mTag;  // 0x44

private:
    /// Queues a request for the state machine and registers the button with the active button
    /// list of its screen so that the state machine gets updated.
    void addRequest(Request request);

    /// Removes the request at the head of the queue.
    void popRequest() {
        if (mStateQueueSize > 0) {
            for (s32 i = 0; i < mStateQueueSize - 1; ++i)
                mStateQueue[i] = mStateQueue[i + 1];
            --mStateQueueSize;
        }
    }

    /// Processes the request at the head of the queue and removes it once it was accepted.
    void processRequest() {
        if (mStateQueueSize == 0)
            return;

        bool accepted;
        switch (static_cast<Request>(mStateQueue[0])) {
        case Request::On:
            accepted = ProcessOn();
            break;
        case Request::Off:
            accepted = ProcessOff();
            break;
        case Request::Down:
            accepted = ProcessDown();
            break;
        case Request::Cancel:
            accepted = ProcessCancel();
            break;
        default:
            return;
        }

        if (accepted)
            popRequest();
    }
};
KSYS_CHECK_SIZE_NX150(ButtonBase, 0x48);

}  // namespace eui
