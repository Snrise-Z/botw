#pragma once

#include <basis/seadTypes.h>
#include <common/aglTextureData.h>
#include <prim/seadSafeString.h>
#include "Game/UI/uiDurationTimer.h"
#include "Game/UI/uiPaneSlideGroupMaybe.h"
#include "Game/UI/uiPaneSlideItemMaybe.h"
#include "Game/UI/uiPictureLoader.h"
#include "Game/UI/uiScreenEx.h"
#include "KingSystem/System/UI/ui2dTextureInfo.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace nn::ui2d {
class Material;
}

namespace eui {
class AnimButton;
class Animator;
class LayoutEx;
}  // namespace eui

namespace uking::ui {

class ScreenSystemWindow01;

/// Updates the file buttons of @a screen so that only the valid save slots are enabled.
/// @return whether the save system is idle.
/// The body (0x7100a66de4) has not been decompiled yet; only its signature is known.
bool updateSaveSlotButtons(ScreenSystemWindow01* screen);

/// The window that lets the player pick a save slot and save the game to it. It is used both by
/// the pause menu ("Save and Quit") and by the title screen load flow.
class ScreenSystemWindow01 : public ScreenEx {
    SEAD_RTTI_OVERRIDE(ScreenSystemWindow01, ScreenEx)

public:
    ScreenSystemWindow01();
    ~ScreenSystemWindow01() override;

    void doAfterBuildLayout_(sead::Heap* heap) override;
    void initializeImpl(sead::Heap* heap) override;
    void releaseResourcesForSystemPause() override;
    void restoreResourcesAfterSystemPause() override;
    void finishClose() override;
    void onUpdate() override;
    void onOpenStart() override;
    void onOpenEnd() override;
    void onCloseStart() override;
    void onCloseEnd() override;
    void onButtonOnStart(eui::AnimButton* button) override;
    void onButtonDownStart(eui::AnimButton* button) override;
    void onButtonDownEnd(eui::AnimButton* button) override;
    const char* getLayoutName_() const override;
    bool isEnableControl() const override;
    void requestOpen() override;
    void requestClose() override;

    /// Opens the window in @a mode; the mode selects which buttons and messages are shown.
    void openWithMode(s32 mode);
    /// Stops every animation and resets the animators to their starting frame.
    void stopAnims();
    /// Deactivates every button.
    void resetButtons();
    /// Handles the box cursor's cancel input.
    void handleCancelInput();
    /// Loads the save slot caption pictures for all valid save slots.
    /// @return whether all requested pictures were loaded.
    bool loadSaveSlotCaptionPictures();
    /// Saves the game once the player confirms "Save and Quit".
    void updateSaveAndQuit();
    /// Shows the date and location of the save slot with the given @a index on the main panes.
    void setSaveSlotInfoPanes(s32 index);
    /// Shows the date and location of the save slot with the given @a index on the file button.
    void setSaveSlotButtonInfoPanes(s32 index);

protected:
    friend bool updateSaveSlotButtons(ScreenSystemWindow01* screen);

    enum ButtonIndex {
        ButtonIndex_Load,  // 0x60
        ButtonIndex_Save,  // 0x61
        ButtonIndex_File00,
        ButtonIndex_File01,
        ButtonIndex_File02,
        ButtonIndex_File03,
        ButtonIndex_File04,
        ButtonIndex_File05,
    };
    static constexpr s32 cNumButtons = 8;
    static constexpr s32 cNumSaveSlots = 6;
    /// The tag of the first file button; the file buttons are indexed by their tag minus this.
    static constexpr s32 cFileButtonTagFirst = 0x62;

    eui::AnimButton* mButtons[cNumButtons];             // 0x3610
    eui::LayoutEx* mFileLayouts[cNumSaveSlots];         // 0x3650
    eui::LayoutEx* mRootLayout;                         // 0x3680
    eui::LayoutEx* mButtonRLayout;                      // 0x3688
    eui::Animator* mToCheckAnimator;                    // 0x3690
    eui::Animator* mAutoSaveAnimator;                   // 0x3698
    eui::Animator* mClearAnimator;                      // 0x36a0
    eui::Animator* mToSavingAnimator;                   // 0x36a8
    eui::Animator* mToSaveAnimator;                     // 0x36b0
    eui::Animator* mPicLoadAnimator;                    // 0x36b8
    eui::Animator* mAutoSaveAnimators[cNumSaveSlots];   // 0x36c0
    eui::Animator* mClearAnimators[cNumSaveSlots];      // 0x36f0
    eui::Animator* mHardModeAnimator;                   // 0x3720
    nn::ui2d::Material* mMaterial;                      // 0x3728
    nn::ui2d::TextureInfo mTextureInfo;                 // 0x3730
    PictureLoader mPictureLoaders[cNumSaveSlots];       // 0x3748
    agl::TextureData mTextureData;                      // 0x48b8
    PaneSlideItemMaybe mPaneSlideItems[cNumSaveSlots];  // 0x49e0
    PaneSlideGroupMaybe mPaneSlideGroup;                // 0x4ad0
    /// The number of save slots that currently hold valid data.
    s32 mNumSaveSlots;  // 0x4b58
    /// Set when the box cursor's cancel input must be handled by the screen.
    bool mCancelRequested;  // 0x4b5c
    /// Set once the player picked the save/load button.
    bool mSaveLoadSelected;  // 0x4b5d
    /// Set while the screen should retry the save request.
    bool mSaveRequestPending;  // 0x4b5e
    /// Set while the file buttons still need to be refreshed.
    bool mUpdateSaveSlotButtonsPending;  // 0x4b5f
    /// Set while the save slot caption pictures still need to be loaded.
    bool mLoadSaveSlotCaptionPicturesPending;  // 0x4b60
    /// Set once the delay before the "Save and Quit" save has been started.
    bool mSaveDelayStarted;  // 0x4b61
    /// Set while the "Save and Quit" save is in progress.
    bool mSaveInProgress;                   // 0x4b62
    DurationTimer mSaveTimer{1.0f};         // 0x4b64
    DurationTimer mSaveAndQuitTimer{1.0f};  // 0x4b7c
};
KSYS_CHECK_SIZE_NX150(ScreenSystemWindow01, 0x4b98);

}  // namespace uking::ui
