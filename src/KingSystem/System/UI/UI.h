#pragma once

#include <gfx/seadColor.h>
#include <heap/seadDisposer.h>
#include <hostio/seadHostIONode.h>
#include <prim/seadSafeString.h>

#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}  // namespace ksys::act

namespace ksys::ui {

/// Manages various pieces of UI state shared across screens.
class UI : public sead::hostio::Node {
    SEAD_SINGLETON_DISPOSER(UI)

public:
    UI();
    virtual ~UI();

    void init();

    /// Sets whether a placed item stock is shown together with its stock count.
    void setPlacedItemStockNum(bool placed, s32 num);
    s32 getTradeItemNum();

    /// How long a screen that waits on the UI stays in its opening state before it may close,
    /// in animation steps.
    f32 getScreenShopCloseTime() const { return mScreenShopCloseTime; }

    /// Returns the number of the choice the player selected in the message screen.
    /// The body (0x71010a70e4) has not been decompiled yet; only its signature is known.
    s32 getSelectedChoiceIdx();

    /// Opens the message screen and shows @a message_set's @a label; @a mode selects the screen
    /// variant.
    void openMessage(const sead::SafeString& message_set, const sead::SafeString& label,
                     const sead::SafeString& message_set2 = sead::SafeString::cEmptyString,
                     const sead::SafeString& label2 = sead::SafeString::cEmptyString, s32 mode = 0);
    /// Returns whether the demo message screen is currently open.
    bool isMessageOpen() const;
    /// Returns whether the message screen opened with openMessage() has finished closing.
    bool isMessageClosed() const;
    /// Returns whether the dungeon title opened with openMessage() in mode 1 has closed.
    bool isDungeonTitleClosed() const;
    /// Closes the demo message screen.
    void closeMessage();
    /// Closes the demo message screen if a message is currently displayed.
    void closeMessageIfOpen();

    /// Returns whether the message dialog screen the NPCs talk through is currently open.
    /// The body (0x71010a5888) has not been decompiled yet; only its signature is known.
    bool isMessageDialogOpen() const;
    /// Returns whether the message dialog screen is showing its message and waiting for the
    /// player to answer.
    /// The body (0x71010a5c68) has not been decompiled yet; only its signature is known.
    bool isMessageDialogWaitingForInput() const;
    /// Closes the message dialog screen, unless it is being shown for another actor than
    /// @a actor. A null @a actor closes the dialog unconditionally.
    /// The body (0x71010a6b98) has not been decompiled yet; only its signature is known.
    void closeMessageDialog(ksys::act::Actor* actor = nullptr);

    /// Returns whether the message dialog screen has finished closing.
    /// The body (0x71010a5e64) has not been decompiled yet; only its signature is known.
    bool isMessageDialogClosed() const;

    /// Opens the message dialog screen with two message sets and labels.
    /// The body (0x71010a6800) has not been decompiled yet; only its signature is known.
    void openMessageDialog(const sead::SafeString& message_set, const sead::SafeString& label,
                           const sead::SafeString& message_set2, const sead::SafeString& label2);

    /// Returns whether the 3D message balloon screen is showing a balloon for @a actor.
    /// The body (0x71010a5b0c) has not been decompiled yet; only its signature is known.
    bool isBalloonOpenForActor(ksys::act::Actor* actor) const;

    /// The item name that the "get item" demo is currently showing.
    sead::FixedSafeString<64>& getMessage() { return mMessage; }

    /// Returns whether the "get item" demo screen is currently open.
    /// The body (0x71010a5cac) has not been decompiled yet; only its signature is known.
    bool isGetDemoOpen() const;
    /// Shows the "get item" demo screen for the item with the given name.
    /// The body (0x71010a66cc) has not been decompiled yet; only its signature is known.
    void openGetDemoMessage(const sead::SafeString& item_name);
    /// Closes the "get item" demo screen.
    /// The body (0x71010a6f04) has not been decompiled yet; only its signature is known.
    void closeGetDemo();

    /// Returns whether the message tips screen is currently open.
    /// The body (0x71010a5c18) has not been decompiled yet; only its signature is known.
    bool isMessageTipsOpen() const;
    /// Opens the message tips screen with @a message_set's @a label, using the guide entry
    /// identified by @a guide_type.
    /// The body (0x71010a6584) has not been decompiled yet; only its signature is known.
    void openMessageTips(const sead::SafeString& message_set, const sead::SafeString& label,
                         s32 guide_type);
    /// Closes the 3D message balloon shown for @a actor on the 3D message balloon screen.
    /// The body (0x71010a6bec) has not been decompiled yet; only its signature is known.
    void closeBalloonForActor(ksys::act::Actor* actor, bool flag);
    /// Opens a 3D message balloon on the 3D message balloon screen that shows @a label from the
    /// message set @a message_set for @a actor, and returns whether it was opened.
    /// The body (0x71010a6454) has not been decompiled yet; only its signature is known.
    bool openBalloon(const sead::SafeString& message_set, const sead::SafeString& label,
                     ksys::act::Actor* actor, f32 duration, bool flag);

private:
    // Whether the "BalloonTextOnOff" trigger parameter is enabled.
    bool mBalloonTextOnOff = true;    // 0x28
    bool mIsPlacedItemStock = false;  // 0x29

    u64 _30 = 0;  // 0x30
    u64 _38 = 0;  // 0x38

    sead::FixedSafeString<64> mMessage;  // 0x40

    s32 _98 = -1;                  // 0x98
    s32 mTradeItemNum = -1;        // 0x9c
    s32 mPlacedItemStockNum = -1;  // 0xa0
    s32 mState = 0;                // 0xa4
    /// How long a screen that waits on the UI stays in its opening state before it may close,
    /// in animation steps.
    f32 mScreenShopCloseTime = 10.0f;  // 0xa8
};
KSYS_CHECK_SIZE_NX150(UI, 0xB0);

/// Closes the message tips screen, if any is open.
/// The body (0x71010a6e48) has not been decompiled yet; only its signature is known.
void closeMessageTipsScreen();

/// Sets the colour that the fade screens use. The body (0x7100f41818) has not been decompiled
/// yet; only its signature is known.
void setFadeColor(const sead::Color4f& color);

/// Returns the index of the screen with the given name, or 99 if no such screen exists.
/// The body (0x71010ad724) has not been decompiled yet; only its signature is known.
s32 getScreenIdxByName(const char* name);

}  // namespace ksys::ui
