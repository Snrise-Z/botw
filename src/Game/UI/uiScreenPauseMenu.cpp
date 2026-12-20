#include "Game/UI/uiScreenPauseMenu.h"

#include <math/seadMathCalcCommon.h>
#include <prim/seadSafeString.h>

#include "Game/UI/uiPaPauseSavePart.h"
#include "Game/UI/uiPartBase.h"
#include "Game/UI/uiPauseMenuDataMgr.h"
#include "Game/UI/uiPauseQuest_00.h"
#include "KingSystem/Framework/frmState.h"
#include "KingSystem/System/UI/euiButtonGroup.h"
#include "KingSystem/System/UI/euiLayoutEx.h"
#include "KingSystem/System/UI/euiPartsEx.h"
#include "KingSystem/System/UI/euiUniteButton.h"
#include "KingSystem/System/UI/ui2dDynamicCastMaybe.h"
#include "nn/ui2d/ui2d_Pane.h"

namespace uking::ui {

static constexpr s32 NumPouchPages = 3;
static constexpr s32 NumCategoryTabs = 7;
static constexpr s32 NumIconPairs = 20;
static constexpr s32 NumStatusIcons = 14;
static constexpr s32 NumPendingEquipmentChanges = 6;

/// The pause menu's static data. Only the default-constructed buffers are created here; the
/// layout name, the pouch page tags and the status-icon table are written by
/// sinit_uiScreenPauseMenu, which still has to be decompiled.
ScreenPauseMenuData sScreenPauseMenuData;

ksys::frm::State<ScreenPauseMenu> sStatePauseMenuInit("ksys::ui::ScreenBaseEx::StateID_Init",
                                                      &ScreenPauseMenu::initEnter,
                                                      &ScreenPauseMenu::initRun,
                                                      &ScreenPauseMenu::initLeave,
                                                      &ScreenPauseMenu::initReceiveMessage);

// NON_MATCHING: codegen only. The compiler inlines nn::ui2d::DynamicCast and PartBase's
// GetRuntimeTypeInfoStatic where the original calls the out-of-line copies, and it assigns the
// string temporaries to different stack slots; the calls, branches and stored values are the same.
void ScreenPauseMenu::initializeImpl(sead::Heap* heap) {
    for (s32 i = 0; i < NumPouchPages; ++i) {
        Page20_00PAScreen* page = nn::ui2d::DynamicCastMaybe<Page20_00PAScreen*>(
            nn::ui2d::DynamicCastMaybe<PartBase*>(getControlByGroupIndex(2, i)));
        mPageScreens[i] = page;
        if (page != nullptr)
            page->initPouchItemSlots(sScreenPauseMenuData.mPouchPageTags[i]);
    }

    mLeftArrowLayout = mLayout->findPartsLayout("Pa_ArrowL_00");
    mRightArrowLayout = mLayout->findPartsLayout("Pa_ArrowR_00");
    for (s32 i = 0; i < NumCategoryTabs; ++i) {
        eui::UniteButton* button =
            nn::ui2d::DynamicCastMaybe<eui::UniteButton*>(mButtonGroup->FindButtonByTag(i + 2));
        if (button == nullptr)
            continue;

        PauseMenuCategoryTab& tab = mCategoryTabs[i];
        tab.mIconAnimPart.init(button);
        tab.mIconAnimPart.setFrame(getPouchCategoryIconAnimIndexMaybe(i));
        tab.mPageScrollPart.init(button->getLayout()->findPartsLayout("Pa_Scroll_00"));
        tab.mGuideStatePart.init(button->getLayout()->findPartsLayout("Pa_Rstick_00"));
        tab.mGuideStatePart.setArrowLayouts(mLeftArrowLayout, mRightArrowLayout);
    }

    PaPauseSavePart* save_part = nn::ui2d::DynamicCastMaybe<PaPauseSavePart*>(
        nn::ui2d::DynamicCastMaybe<PartBase*>(getControlByGroupIndex(0, 0)));
    mSavePart = save_part;
    if (save_part != nullptr)
        save_part->cacheSystemTabButtons();

    mQuestPart = nn::ui2d::DynamicCastMaybe<PauseQuest_00*>(
        nn::ui2d::DynamicCastMaybe<PartBase*>(getControlByGroupIndex(1, 0)));

    mIconPairs.allocBuffer(NumIconPairs, heap);
    {
        sead::FixedSafeString<64> smokeName;
        sead::FixedSafeString<64> electName;
        for (s32 i = 0; i < NumIconPairs; ++i) {
            eui::LayoutEx* smoke_layout;
            eui::LayoutEx* elect_layout;
            if (i == 0) {
                smoke_layout = findPartsLayout_("Pa_IconSmoke_00");
                elect_layout = findPartsLayout_("Pa_IconElect_00");
            } else {
                smokeName.format("Pa_IconSmoke_%02d", i);
                electName.format("Pa_IconElect_%02d", i);

                eui::PartsEx* parts =
                    nn::ui2d::DynamicCast<eui::PartsEx*>(findPartsPaneByPath(smokeName, nullptr));
                smoke_layout =
                    createPartsLayout(heap, 1, parts != nullptr ? parts->mLayout : nullptr,
                                      smokeName, parts, true, true);
                parts =
                    nn::ui2d::DynamicCast<eui::PartsEx*>(findPartsPaneByPath(electName, nullptr));
                elect_layout =
                    createPartsLayout(heap, 1, parts != nullptr ? parts->mLayout : nullptr,
                                      electName, parts, true, true);
            }

            ItemIconSmokeElectPairMaybe& pair = mIconPairs[i];
            pair.init(smoke_layout, elect_layout);
            for (s32 j = 0; j < 2; ++j) {
                eui::LayoutEx* layout = pair.getLayout(j);
                if (layout == nullptr)
                    continue;
                layout->mPane->mPosition = {};
                layout->mPane->mFlags |= 1 << nn::ui2d::PaneFlag_IsGlobalMatrixDirty;
            }
        }
    }

    mCheckParts.allocBuffer(NumStatusIcons, heap);
    for (s32 i = 0; i < NumStatusIcons; ++i) {
        PauseMenuIconData& icon = sScreenPauseMenuData.mStatusIcons[i];
        eui::LayoutEx* layout = findPartsLayout_(icon.mName.cstr());
        if (layout == nullptr)
            continue;

        mCheckParts[i].init(layout);
        layout->mPane->mPosition = {};
        layout->mPane->mFlags |= 1 << nn::ui2d::PaneFlag_IsGlobalMatrixDirty;
    }

    mButtonGroup->SetDecisionButtonsAndDeactivate();

    PaneSlideGroupMaybe::InitArg arg;
    arg.dir = 3;
    arg.paneSpacing = 1700.0f;
    arg.start = {0.0f, 0.0f};
    arg.end = {0.0f, 0.0f};
    arg.paneNum = NumPouchPages;

    PaneSlideGroupMaybe::SpringArg spring;
    spring.gain = 0.28f;
    spring.maxStep = 300.0f;
    spring.deadzone = 0.1f;

    mPaneSlideGroup.initPaneSlideGroup(heap, this, arg, spring);
    mPaneSlideGroup.addPane(&mPouchPageSlideItems[2].mSlideItem);
    mPaneSlideGroup.addPane(&mPouchPageSlideItems[0].mSlideItem);
    mPaneSlideGroup.addPane(&mPouchPageSlideItems[1].mSlideItem);

    for (s32 i = 0; i < NumPouchPages; ++i) {
        PouchPageSlideItem& item = mPouchPageSlideItems[i];
        item.mPanes.allocBuffer(NumPouchPages, heap);
        for (s32 j = 0; j < NumPouchPages; ++j)
            item.mPanes[j] = nullptr;
        item.mNumPanes = 2;
    }

    mPouchPageTranslate = getPartsRootPaneTranslateX(mPageScreens[1]);
    mPouchPageSpacing = sead::Mathf::abs(getPartsRootPaneTranslateX(mPageScreens[1]).x -
                                         getPartsRootPaneTranslateX(mPageScreens[0]).x);
    mPouchPageTag = sScreenPauseMenuData.mPouchPageTags[mPouchPageTagIndex];
    mPouchArrowTagL = 77;
    mPouchArrowTagR = 69;
    mBoxCursorAngleThreshold = 0.17453292f;

    // The original formats a label for every category tab and assigns it to a string that is not
    // read back afterwards; reproduced here so the formatting call and its string are preserved.
    sead::SafeString label;
    sead::FixedSafeString<64> tmp;
    for (s32 i = 0; i < NumCategoryTabs; ++i) {
        tmp.format("パラメータ表示設定[%d]", i);
        label = tmp;
    }

    mPauseMenuDataMgr = PauseMenuDataMgr::instance();
    mMessageTransceiver.setInitialState(&sStatePauseMenuInit);

    mPendingEquipmentChanges.allocBuffer(NumPendingEquipmentChanges, heap);
    initDurationTimerSeconds(&mTimer, 1.0f);
}

}  // namespace uking::ui
