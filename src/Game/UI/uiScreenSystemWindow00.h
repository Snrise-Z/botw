#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>
#include "Game/UI/uiScreenEx.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}  // namespace sead

namespace eui {
class AnimButton;
class Animator;
class LayoutEx;
class MessageString;
}  // namespace eui

namespace uking::ui {

class PouchItem;

/// The generic system window used for confirmations and inventory commands. It builds its button
/// layout based on a mode selected by the caller.
class ScreenSystemWindow00 : public ScreenEx {
    SEAD_RTTI_OVERRIDE(ScreenSystemWindow00, ScreenEx)

public:
    ScreenSystemWindow00();
    ~ScreenSystemWindow00() override;

    void initializeImpl(sead::Heap* heap) override;
    void onUpdate() override;
    void onOpenStart() override;
    void onOpenEnd() override;
    const char* getLayoutName_() const override;
    bool isEnableControl() const override;

    /// Sets up the buttons and their messages for @a mode. @a defaultMsg is unused; the messages
    /// are always looked up in the window's own message set. @a item is the item the commands
    /// apply to and may be null.
    virtual void setupButtonsForModeWithDefaultMsg(s32 mode, const sead::SafeString& defaultMsg,
                                                   PouchItem* item);

    /// Sets up the buttons for @a mode from the given message ids. @a defaultMsg is unused. @a item
    /// is the item the commands apply to and may be null.
    virtual void setupButtonsForMode(s32 mode, const sead::SafeString& textId,
                                     const sead::SafeString& button1Id,
                                     const sead::SafeString& button2Id,
                                     const sead::SafeString& defaultMsg, PouchItem* item);

    void setupOneButtonLayout(const eui::MessageString& text, const eui::MessageString& button);
    void setupTwoButtonLayout(const eui::MessageString& text, const eui::MessageString& button1,
                              const eui::MessageString& button2);
    void updateInventoryItemCommandButtonsByItemType(const sead::SafeString& name, PouchItem* item);
    void updateInventoryUnequippedItemCommandButtons(const sead::SafeString& name);
    void updateInventoryEquippedItemCommandButtons(const sead::SafeString& name);
    void updateInventoryFlashbackItemCommandButtons();
    void updateInventoryMaterialCommandButtons(const sead::SafeString& name);
    void updateInventoryRoastFoodCommandButtons(const sead::SafeString& name);
    void updateInventoryFoodCommandButtons(const sead::SafeString& name);
    void updateInventoryOtherItemCommandButtons(const sead::SafeString& name);

private:
    eui::Animator* mTypeAnimator = nullptr;        // 0x3610
    eui::Animator* mDefaultAnimatorIn = nullptr;   // 0x3618
    eui::Animator* mDefaultAnimatorOut = nullptr;  // 0x3620
    eui::Animator* mInLongAnimator = nullptr;      // 0x3628
    eui::Animator* mOutLongAnimator = nullptr;     // 0x3630
    eui::LayoutEx* mRootLayout;                    // 0x3638
    eui::LayoutEx* mButtonC00Layout;               // 0x3640
    eui::LayoutEx* mButtonL00Layout;               // 0x3648
    eui::LayoutEx* mButtonR00Layout;               // 0x3650
    eui::LayoutEx* mButton00Layout;                // 0x3658
    eui::LayoutEx* mButton01Layout;                // 0x3660
    eui::LayoutEx* mButton02Layout;                // 0x3668
    eui::LayoutEx* mButton03Layout;                // 0x3670
    eui::AnimButton* mButtonC00;                   // 0x3678
    eui::AnimButton* mButtonL00;                   // 0x3680
    eui::AnimButton* mButtonR00;                   // 0x3688
    eui::AnimButton* mButton00;                    // 0x3690
    eui::AnimButton* mButton01;                    // 0x3698
    eui::AnimButton* mButton02;                    // 0x36a0
    eui::AnimButton* mButton03;                    // 0x36a8
    s32 mMode = 15;                                // 0x36b0
    PouchItem* mItem = nullptr;                    // 0x36b8
    /// Whether the window currently shows a food item that is not roast food.
    bool mIsFoodItem = false;           // 0x36c0
    bool mDecideButtonPressed = false;  // 0x36c1
    bool mCancelButtonPressed = false;  // 0x36c2
    s32 mDecideButtonIndex = -1;        // 0x36c4
    s32 mCancelButtonIndex = -1;        // 0x36c8
    /// The command the window acts on when a button is pressed.
    s32 mCommandType = 4;  // 0x36cc
};
KSYS_CHECK_SIZE_NX150(ScreenSystemWindow00, 0x36d0);

}  // namespace uking::ui
