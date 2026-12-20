#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>

#include "Game/UI/uiCheckAnimPart.h"
#include "Game/UI/uiDurationTimer.h"
#include "Game/UI/uiGuideStatePart.h"
#include "Game/UI/uiIconAnimPart.h"
#include "Game/UI/uiItemIconSmokeElectPairMaybe.h"
#include "Game/UI/uiPage20_00PAScreen.h"
#include "Game/UI/uiPageScrollPart.h"
#include "Game/UI/uiPaneSlideGroupMaybe.h"
#include "Game/UI/uiPaneSlideItemMaybe.h"
#include "Game/UI/uiScreenEx.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class Message;
}  // namespace ksys

namespace eui {
class LayoutEx;
}  // namespace eui

namespace nn::ui2d {
class Pane;
}  // namespace nn::ui2d

namespace sead {
class Heap;
}  // namespace sead

namespace uking::ui {

class PaPauseSavePart;
class PartBase;
class PauseMenuDataMgr;
class PauseQuest_00;
class PouchItem;

/// @return the animation frame that shows the icon of the given pouch category.
s32 getPouchCategoryIconAnimIndexMaybe(s32 category);

/// @return the translate of the root pane of the given part's layout.
sead::Vector2f getPartsRootPaneTranslateX(PartBase* part);

/// An entry of the pause menu's status-icon table.
struct PauseMenuIconData {
    s32 mIndex;              // 0x00
    sead::SafeString mName;  // 0x08
};
KSYS_CHECK_SIZE_NX150(PauseMenuIconData, 0x18);

/// An equipment change that the pause menu applies when the player leaves it.
struct PendingEquipmentChange {
    PouchItem* mItem = nullptr;  // 0x00
    bool mPerformed = false;     // 0x08
};
KSYS_CHECK_SIZE_NX150(PendingEquipmentChange, 0x10);

/// Static data of the pause menu: the layout name, the pouch page tags and the status-icon table.
/// The object lives in the pause menu's translation unit; the remaining fields are not used yet.
struct ScreenPauseMenuData {
    u8 _0[0x150];                                  // 0x000
    sead::SafeString mLayoutName;                  // 0x150
    u8 _160[0x10];                                 // 0x160
    sead::Buffer<s32> mPouchPageTags;              // 0x170
    sead::Buffer<PauseMenuIconData> mStatusIcons;  // 0x180
    u8 _190[0x5f0];                                // 0x190
};
KSYS_CHECK_SIZE_NX150(ScreenPauseMenuData, 0x780);

/// A category tab of the pause menu.
struct PauseMenuCategoryTab {
    IconAnimPart mIconAnimPart;      // 0x00
    PageScrollPart mPageScrollPart;  // 0x18
    GuideStatePart mGuideStatePart;  // 0x48
};
KSYS_CHECK_SIZE_NX150(PauseMenuCategoryTab, 0x80);

/// A pouch page of the pause menu: the slide item that moves it and the panes it is made of.
struct PouchPageSlideItem {
    PaneSlideItemMaybe mSlideItem;         // 0x00
    sead::Buffer<nn::ui2d::Pane*> mPanes;  // 0x28
    s32 mNumPanes = 0;                     // 0x38
    u32 _3c = 0;                           // 0x3c
};
KSYS_CHECK_SIZE_NX150(PouchPageSlideItem, 0x40);

/// The pause menu screen.
class ScreenPauseMenu : public ScreenEx {
    SEAD_RTTI_OVERRIDE(ScreenPauseMenu, ScreenEx)

public:
    ScreenPauseMenu();
    ~ScreenPauseMenu() override;

    void initializeImpl(sead::Heap* heap) override;

    // State callbacks of the pause menu's state machine.
    void initEnter();
    void initRun();
    void initLeave();
    bool initReceiveMessage(const ksys::Message& message);

private:
    PauseMenuDataMgr* mPauseMenuDataMgr = nullptr;                  // 0x3610
    u8 _3618[0x3c];                                                 // 0x3618
    sead::Vector2f mPouchPageTranslate;                             // 0x3654
    f32 mPouchPageSpacing = 0;                                      // 0x365c
    u8 _3660[0x18];                                                 // 0x3660
    PauseMenuCategoryTab mCategoryTabs[7];                          // 0x3678
    u8 _39f8[8];                                                    // 0x39f8
    Page20_00PAScreen* mPageScreens[3] = {};                        // 0x3a00
    u8 mPouchPageTagIndex = 0;                                      // 0x3a18
    u8 _3a19[7];                                                    // 0x3a19
    eui::LayoutEx* mLeftArrowLayout = nullptr;                      // 0x3a20
    eui::LayoutEx* mRightArrowLayout = nullptr;                     // 0x3a28
    u8 _3a30[8];                                                    // 0x3a30
    PaneSlideGroupMaybe mPaneSlideGroup;                            // 0x3a38
    PouchPageSlideItem mPouchPageSlideItems[3];                     // 0x3ac0
    s32 mPouchPageTag = 0;                                          // 0x3b80
    s32 mPouchArrowTagL = 0;                                        // 0x3b84
    s32 mPouchArrowTagR = 0;                                        // 0x3b88
    PaPauseSavePart* mSavePart = nullptr;                           // 0x3b90
    PauseQuest_00* mQuestPart = nullptr;                            // 0x3b98
    u8 _3ba0[0x38];                                                 // 0x3ba0
    sead::Buffer<PendingEquipmentChange> mPendingEquipmentChanges;  // 0x3bd8
    sead::Buffer<ItemIconSmokeElectPairMaybe> mIconPairs;           // 0x3be8
    s32 mNumPouchTabs = 0;                                          // 0x3bf8
    u8 _3bfc[4];                                                    // 0x3bfc
    sead::Buffer<CheckAnimPart> mCheckParts;                        // 0x3c00
    u8 _3c10[4];                                                    // 0x3c10
    DurationTimer mTimer;                                           // 0x3c14
    u8 _3c2c[0x44];                                                 // 0x3c2c
};
KSYS_CHECK_SIZE_NX150(ScreenPauseMenu, 0x3c70);

}  // namespace uking::ui
