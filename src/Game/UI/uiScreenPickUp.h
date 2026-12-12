#pragma once

#include <prim/seadSafeString.h>
#include "Game/UI/uiDurationTimer.h"
#include "Game/UI/uiPauseMenuDataMgr.h"
#include "Game/UI/uiPickUpWinIconResource.h"
#include "Game/UI/uiPickUpWinMaterial.h"
#include "Game/UI/uiScreenEx.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/System/UI/euiLayoutEx.h"
#include "KingSystem/System/UI/ui2dTextureInfo.h"

namespace ksys::res {
class Handle;
}

namespace sead {
class Heap;
}

namespace uking::ui {

/// The "picked up item" window shown when the player obtains an item.
class ScreenPickUp : public ScreenEx {
    SEAD_RTTI_OVERRIDE(ScreenPickUp, ScreenEx)

public:
    /// One of the windows used to display a picked up item. They are preallocated by the screen.
    class PickUpWin : public DurationTimer {
    public:
        void setItem(const sead::SafeString& item);
        void initLayout(sead::Heap* heap);
        void update();
        void resetAndRestoreCaptureTexture();
        void applyLoadedItemIconTexture();
        void updateEquipCompareAnim();
        void requestLoadItemIcon(const sead::SafeString& path);

    private:
        sead::FixedSafeString<64> mItemName;           // 0x18
        PouchItemType mType = PouchItemType::Invalid;  // 0x70
        ScreenEx* mParent = nullptr;                   // 0x78
        eui::LayoutEx* mLayout = nullptr;              // 0x80
        eui::Animator* mColorAnimator = nullptr;       // 0x88
        eui::Animator* mGuideOutAnimator = nullptr;    // 0x90
        eui::Animator* mGuideOffAnimator = nullptr;    // 0x98
        eui::Animator* mFlashAnimator = nullptr;       // 0xa0
        ksys::res::Handle* mIconHandle = nullptr;      // 0xa8
        nn::ui2d::TextureInfo mTextureInfo;            // 0xb0
        nn::util::Float3 mCurrentPos;                  // 0xc8
        nn::util::Float3 mTargetPos;                   // 0xd4
        bool mAtTarget = false;                        // 0xe0
        bool mWasAtTarget = false;                     // 0xe1
        bool mTargetChanged = false;                   // 0xe2
        bool mFinished = false;                        // 0xe3
        bool mIconLoadRequested = false;               // 0xe4
        s8 mState = -1;                                // 0xe5
        bool mNeedsReset = false;                      // 0xe6
    };
    KSYS_CHECK_SIZE_NX150(PickUpWin, 0xe8);
};

}  // namespace uking::ui
