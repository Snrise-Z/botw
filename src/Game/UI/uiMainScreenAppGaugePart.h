#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/System/UI/euiLayoutEx.h"
#include "KingSystem/System/UI/ui2dTextureInfo.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::res {
class Handle;
}

namespace sead {
class Heap;
}

namespace nn::ui2d {
class Material;
class Pane;
}  // namespace nn::ui2d

namespace uking::ui {

/// The rune cooldown gauge shown on the main screen (the "app gauge").
class MainScreenAppGaugePart {
public:
    MainScreenAppGaugePart();
    virtual ~MainScreenAppGaugePart();

    void init(eui::LayoutEx* layout, sead::Heap* heap);
    void update();

private:
    eui::LayoutEx* mLayout = nullptr;           // 0x08
    eui::Animator* mGaugeAnimator = nullptr;    // 0x10
    eui::Animator* mIconOffAnimator = nullptr;  // 0x18
    eui::Animator* mFullAnimator = nullptr;     // 0x20
    eui::Animator* mOutAnimator = nullptr;      // 0x28
    f32 mGaugeProgress = 0;                     // 0x30
    bool mWasActive = false;                    // 0x34
    bool mRuneChanged = false;                  // 0x35
    bool mResourceLoading = false;              // 0x36
    u8 _37 = 0;                                 // 0x37
    s32 mCurrentItem = -1;                      // 0x38
    s32 mPrevItem = -1;                         // 0x3c
    s32 mState = -1;                            // 0x40
    s32 mPrevState = -1;                        // 0x44
    ksys::res::Handle* mHandle = nullptr;       // 0x48
    nn::ui2d::Material* mMaterial0 = nullptr;   // 0x50
    nn::ui2d::Material* mMaterial1 = nullptr;   // 0x58
    nn::ui2d::Pane* mCapturePane = nullptr;     // 0x60
    nn::ui2d::TextureInfo mTextureInfo;         // 0x68
};
KSYS_CHECK_SIZE_NX150(MainScreenAppGaugePart, 0x80);

}  // namespace uking::ui
