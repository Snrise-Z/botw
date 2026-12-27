#pragma once

#include <prim/seadSafeString.h>
#include "Game/UI/uiScreenEx.h"
#include "Game/UI/uiSlideObject.h"
#include "Game/UI/uiTextureSlotArray.h"

namespace uking::ui {

class PartBase;
class ShopBtnList5ListControl;

/// The scrolling shop list with five entries per page.
class ScreenShopBtnList5 : public ScreenEx {
    SEAD_RTTI_OVERRIDE(ScreenShopBtnList5, ScreenEx)

public:
    ScreenShopBtnList5();
    ~ScreenShopBtnList5() override;

    const char* getLayoutName_() const override;
    void initializeImpl(sead::Heap* heap) override;
    void onOpenEnd() override;
    void onCloseStart() override;
    bool isEnableControl() const override;

    void openGuidePanes();
    void closeGuidePanes();
    void setListActive(bool active);
    void setGuideMessage(s32 mode, bool alternate);
    bool isAnyButtonDown() const;

private:
    void setGuideText(const sead::SafeString& id, bool alternate);

    ShopBtnList5ListControl* mList;      // 0x3610
    eui::Animator* mTypeAnimator;        // 0x3618
    eui::Animator* mHaveNumOffAnimator;  // 0x3620
    bool mPlayCloseSound;                // 0x3628
};
KSYS_CHECK_SIZE_NX150(ScreenShopBtnList5, 0x3630);

/// The fixed shop list, with one icon texture slot per button.
class ScreenShopBtnList15 : public ScreenEx {
    SEAD_RTTI_OVERRIDE(ScreenShopBtnList15, ScreenEx)

public:
    ScreenShopBtnList15();
    ~ScreenShopBtnList15() override;

    const char* getLayoutName_() const override;
    void onUpdate() override;
    void onCloseStart() override;
    void onButtonOnStart(eui::AnimButton* button) override;
    void onButtonDownStart(eui::AnimButton* button) override;
    bool isEnableControl() const override;

    void setButtonsActive(bool active);
    void openGuidePanes();
    void closeGuidePanes();
    bool isAnyButtonDown() const;

private:
    static constexpr s32 FirstButtonTag = 0x7a;
    static constexpr s32 NumButtons = 15;

    TextureSlotArray mIconTextureSlots;  // 0x3610
};
KSYS_CHECK_SIZE_NX150(ScreenShopBtnList15, 0x36e0);

/// Shop list organised by pouch category, with twenty entries per page.
class ScreenShopBtnList20 : public ScreenEx {
    SEAD_RTTI_OVERRIDE(ScreenShopBtnList20, ScreenEx)

public:
    ScreenShopBtnList20();
    ~ScreenShopBtnList20() override;

    const char* getLayoutName_() const override;
    void onButtonOnStart(eui::AnimButton* button) override;

    void stopTypeAnimAtMax();
    void setListActive(bool active);
    void playListSound(s32 sound);
    bool isAnyButtonDown() const;

private:
    SlideObject* mList;                       // 0x3610
    SlideObject::SlideSound mSlideSounds[3];  // 0x3618
    eui::Animator* mTypeAnimator;             // 0x3840
    PartBase* mGuideParts[3];                 // 0x3848
    s32 mPendingGuideMode;                    // 0x3860
    bool mPlayCloseSound;                     // 0x3864
    eui::AnimButton* mDecidedButton;          // 0x3868
};
KSYS_CHECK_SIZE_NX150(ScreenShopBtnList20, 0x3870);

}  // namespace uking::ui
