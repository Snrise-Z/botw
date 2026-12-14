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

    enum Flag : u16 {
        Flag_On = 0x0001,
        Flag_Off = 0x0002,
        Flag_Down = 0x0004,
        Flag_Cancel = 0x0008,
        Flag_Active = 0x0010,
        Flag_DecisionButton = 0x0020,
        Flag_OnOffState = 0x0040,
        Flag_RepeatOn = 0x0080,
        Flag_NoTrigTouchOn = 0x0100,
        Flag_DownWithTouchOn = 0x0200,
        Flag_DragButton = 0x0400,
        /// Set by AnimButton's constructor; HoverButton clears it during initialisation.
        Flag_AnimButton = 0x2000,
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

protected:
    nn::util::IntrusiveListNode mLink;  // 0x28
    State mState;                       // 0x38
    u8 _39;                             // 0x39
    u16 mFlags;                         // 0x3a
    u8 mStateQueue[4];                  // 0x3c
    s32 mStateQueueSize;                // 0x40
};
KSYS_CHECK_SIZE_NX150(ButtonBase, 0x48);

}  // namespace eui
