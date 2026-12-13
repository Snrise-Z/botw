#pragma once

#include "KingSystem/System/UI/uiScreenBaseEx.h"
#include "KingSystem/Utils/Types.h"

namespace eui {
class Animator;
class UniteButton;
}  // namespace eui

namespace nn::ui2d {
class Pane;
}

namespace ksys::ui {

class ScreenErrorViewer : public ScreenBaseEx {
    SEAD_RTTI_OVERRIDE(ScreenErrorViewer, ScreenBaseEx)

public:
    ScreenErrorViewer();

private:
    /// One entry of the sorted table used to look up error information by id.
    struct ErrorInfo {
        u32 id;      // 0x00
        s32 parent;  // 0x04
        s32 value;   // 0x08
    };
    static const ErrorInfo sErrorInfos[256];

    s32 mNumErrorInfos = 0x100;                      // 0x300
    const ErrorInfo* mErrorInfos = sErrorInfos;      // 0x308
    s32 mErrorId = -1;                               // 0x310
    u32 _314 = 0;                                    // 0x314
    f32 mTextPos = 0;                                // 0x318
    bool mFlag = false;                              // 0x31c
    u8 _31d = 0;                                     // 0x31d
    eui::Animator* mBtnOffAnimator = nullptr;        // 0x320
    eui::Animator* mScrollBarOffAnimator = nullptr;  // 0x328
    eui::Animator* mTitleOffAnimator = nullptr;      // 0x330
    eui::Animator* mMaskOffAnimator = nullptr;       // 0x338
    eui::UniteButton* mBtnDialog = nullptr;          // 0x340
    eui::UniteButton* mBtnDialogL = nullptr;         // 0x348
    eui::UniteButton* mBtnDialogR = nullptr;         // 0x350
    nn::ui2d::Pane* mSlideButtonPane = nullptr;      // 0x358
    f32 mStartPos = 0;                               // 0x360
    f32 mEndPos = 0;                                 // 0x364
    u32 _368 = 0;                                    // 0x368
};
KSYS_CHECK_SIZE_NX150(ScreenErrorViewer, 0x370);

}  // namespace ksys::ui
