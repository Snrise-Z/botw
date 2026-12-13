#pragma once

#include "KingSystem/System/UI/euiLayoutEx.h"
#include "KingSystem/System/UI/uiMessageTipsControl.h"
#include "KingSystem/System/UI/uiScreenBaseEx.h"

namespace ksys::ui {

class ScreenMessageTips : public ScreenBaseEx {
    SEAD_RTTI_OVERRIDE(ScreenMessageTips, ScreenBaseEx)

public:
    ScreenMessageTips();
    ~ScreenMessageTips() override;

    void doDraw_(const eui::DrawInfoEx::RenderBufferInfo* info) override;

private:
    /// The "Pa_ABtn_00" A-button prompt part and its "DecideOut" animator.
    eui::LayoutEx* mABtnLayout = nullptr;         // 0x300
    eui::Animator* mDecideOutAnimator = nullptr;  // 0x308
    bool mABtnOpen = false;                       // 0x310

    MessageTipsControl mControl;  // 0x318

    /// Guide type currently selected, indexing the Guide_* table; cNoGuideType when none.
    u32 mGuideType;  // 0x3a8
    /// Guide type settled on screen; the guide update only runs while this equals mGuideType.
    u32 mDisplayedGuideType;  // 0x3ac
    /// Display condition flags for the current guide.
    u32 mGuideFlags;  // 0x3b0

    /// Stored in mGuideType/mDisplayedGuideType while no guide is being shown.
    static constexpr u32 cNoGuideType = 0x1d;
};

KSYS_CHECK_SIZE_NX150(ScreenMessageTips, 0x3b8);

}  // namespace ksys::ui
