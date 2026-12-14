#pragma once

#include <basis/seadTypes.h>
#include <container/seadObjList.h>
#include <prim/seadSafeString.h>
#include <thread/seadCriticalSection.h>
#include "Game/UI/uiDurationTimer.h"
#include "Game/UI/uiPartBase.h"
#include "KingSystem/Utils/Types.h"

namespace eui {
class LayoutEx;
}

namespace uking::ui {

/// The message and info text shown on the main screen (item pickups, Sheikah Sensor strings, ...).
class MainScreenMsgPart : public PartBase {
public:
    NN_RUNTIME_TYPEINFO(PartBase)

    explicit MainScreenMsgPart(eui::LayoutEx* owner);
    ~MainScreenMsgPart() override;

    virtual void init();
    virtual void update();

    bool requestOpen(bool param) override;

    virtual void onScreenUnload();
    void onMenuClosed();

    /// Displays the message at the front of the queue and fills in the text widget.
    void displayQueuedMessage();

    /// Queues a message of the given type with the given text.
    void queueInfoString(s32 type, const sead::SafeString& text);

    /// Queues a message of the given type without text.
    void pushMessage(s32 type);

private:
    /// One queued message.
    struct Message {
        s32 mType = -1;                   // 0x00
        sead::FixedSafeString<64> mText;  // 0x08
        u8 mFlag = 0;                     // 0x60
    };
    KSYS_CHECK_SIZE_NX150(Message, 0x68);

    uking::ui::DurationTimer mTimer;               // 0x130
    s32 mMessageType = -1;                         // 0x148
    sead::FixedSafeString<64> mText;               // 0x150
    u8 mMessageFlag = 0;                           // 0x1a8
    sead::CriticalSection mQueueMutex;             // 0x1b0
    sead::FixedObjList<Message, 3> mMessageQueue;  // 0x1f0
    u8 mDisplayState = 0;                          // 0x388
};
KSYS_CHECK_SIZE_NX150(MainScreenMsgPart, 0x390);

}  // namespace uking::ui
