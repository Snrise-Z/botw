#include "Game/UI/uiScreenShopBtnList.h"

#include "Game/UI/UiShopMgr.h"
#include "Game/UI/uiShopBtnList5ListControl.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/System/UI/euiButtonGroup.h"
#include "KingSystem/System/UI/euiLayoutEx.h"

namespace uking::ui {

static const sead::SafeString sLayoutName5("ShopBtnList5_00");
static const sead::SafeString sMessageSet5("LayoutMsg/ShopBtnList5_00");
static const sead::SafeString sLayoutName20("ShopBtnList20_00");

namespace {

void openGuide(eui::LayoutEx* layout) {
    if (layout && (layout->mAnimState == 0 || layout->mAnimState == 3))
        layout->startAnimOpenImpl_(false, static_cast<eui::LayoutEx::OpenAnim>(0), true);
}

void closeGuide(eui::LayoutEx* layout) {
    if (layout && (layout->mAnimState == 1 || layout->mAnimState == 2))
        layout->startAnimCloseImpl_(false, false);
}

}  // namespace

const char* ScreenShopBtnList5::getLayoutName_() const {
    return sLayoutName5.cstr();
}

void ScreenShopBtnList5::initializeImpl(sead::Heap* heap) {
    mTypeAnimator = mLayout->createAnimatorAuto("Type", true);
    if (mTypeAnimator)
        mTypeAnimator->StopAtMin();
    mHaveNumOffAnimator = mLayout->createAnimatorAuto("HaveNumOff", true);
    if (mHaveNumOffAnimator)
        mHaveNumOffAnimator->StopAtMin();
}

void ScreenShopBtnList5::openGuidePanes() {
    openGuide(findPartsLayout_("Pa_GuideA_00"));
    openGuide(findPartsLayout_("Pa_GuideB_00"));
}

void ScreenShopBtnList5::onOpenEnd() {
    if (mList)
        mList->focusContentByIndexInAll(0);
}

void ScreenShopBtnList5::onCloseStart() {
    closeGuidePanes();
    if (mPlayCloseSound)
        invokeSoundLink2Event_("mc_Close");
}

void ScreenShopBtnList5::closeGuidePanes() {
    closeGuide(findPartsLayout_("Pa_GuideA_00"));
    closeGuide(findPartsLayout_("Pa_GuideB_00"));
}

void ScreenShopBtnList5::setListActive(bool active) {
    if (mList)
        mList->setActive(active);
}

inline void ScreenShopBtnList5::setGuideText(const sead::SafeString& id, bool alternate) {
    eui::MessageString message;
    getMessage(sMessageSet5, id, message);
    if (alternate)
        setWidgetString_0(mLayout, "T_Guide_03", message);
    else
        setWidgetString_0(mLayout, "T_Guide_00", message);
}

// NON_MATCHING: For mode 5 the compiler schedules the widget name address and the
// initialization of the temporary SafeString in the opposite order for each widget.
void ScreenShopBtnList5::setGuideMessage(s32 mode, bool alternate) {
    if (alternate && mTypeAnimator)
        mTypeAnimator->StopAtMax();

    switch (mode) {
    case 3:
        setGuideText("0003", alternate);
        break;
    case 5:
        setGuideText("0004", alternate);
        if (mHaveNumOffAnimator)
            mHaveNumOffAnimator->StopAtMax();
        return;
    case 11:
        setGuideText("0006", alternate);
        break;
    case 12:
        setGuideText("0007", alternate);
        break;
    case 13:
        setGuideText("0008", alternate);
        break;
    case 14:
        setGuideText("0005", alternate);
        break;
    default:
        setGuideText("0002", alternate);
        break;
    }

    if (mHaveNumOffAnimator)
        mHaveNumOffAnimator->StopAtMin();
    eui::MessageString message;
    getMessage(sMessageSet5, "0001", message);
    setWidgetString_0(mLayout, "T_Guide_02", message);
}

bool ScreenShopBtnList5::isAnyButtonDown() const {
    return mButtonGroup->FindDownButton() != nullptr;
}

bool ScreenShopBtnList5::isEnableControl() const {
    return true;
}

const char* ScreenShopBtnList15::getLayoutName_() const {
    return "ShopBtnList15_00";
}

void ScreenShopBtnList15::onUpdate() {
    mIconTextureSlots.updateLoads();
}

void ScreenShopBtnList15::setButtonsActive(bool active) {
    for (s32 i = 0; i < NumButtons; ++i) {
        if (auto* button = mButtonGroup->FindButtonByTag(FirstButtonTag + i))
            button->SetActive(active);
    }
}

void ScreenShopBtnList15::openGuidePanes() {
    openGuide(findPartsLayout_("Pa_GuideA_00"));
    openGuide(findPartsLayout_("Pa_GuideB_00"));
}

void ScreenShopBtnList15::onCloseStart() {
    closeGuidePanes();
}

void ScreenShopBtnList15::closeGuidePanes() {
    closeGuide(findPartsLayout_("Pa_GuideA_00"));
    closeGuide(findPartsLayout_("Pa_GuideB_00"));
}

void ScreenShopBtnList15::onButtonOnStart(eui::AnimButton* button) {
    const u32 index = u32(button->mTag) - FirstButtonTag;
    if (index < NumButtons)
        UiShopMgr::instance()->setSelectedShopItemIndex(s32(index));
}

void ScreenShopBtnList15::onButtonDownStart(eui::AnimButton* button) {
    UiShopMgr::instance()->onShopItemDecided(nullptr);
}

bool ScreenShopBtnList15::isAnyButtonDown() const {
    return mButtonGroup->FindDownButton() != nullptr;
}

bool ScreenShopBtnList15::isEnableControl() const {
    return true;
}

const char* ScreenShopBtnList20::getLayoutName_() const {
    return sLayoutName20.cstr();
}

void ScreenShopBtnList20::onButtonOnStart(eui::AnimButton* button) {
    mDecidedButton = nullptr;
}

void ScreenShopBtnList20::stopTypeAnimAtMax() {
    if (mTypeAnimator)
        mTypeAnimator->StopAtMax();
}

void ScreenShopBtnList20::setListActive(bool active) {
    if (mList)
        mList->setActive(active);
}

void ScreenShopBtnList20::playListSound(s32 sound) {
    switch (sound) {
    case 0:
        invokeSoundLink2Event_("mc_Decide");
        break;
    case 1:
        invokeSoundLink2Event_("mc_prohibited");
        break;
    case 2:
        invokeSoundLink2Event_("mc_Sort");
        break;
    case 3:
        invokeSoundLink2Event_("mc_Carry");
        break;
    case 4:
        invokeSoundLink2Event_("mc_CarryEnd");
        break;
    }
}

bool ScreenShopBtnList20::isAnyButtonDown() const {
    return mButtonGroup->FindDownButton() != nullptr;
}

}  // namespace uking::ui
