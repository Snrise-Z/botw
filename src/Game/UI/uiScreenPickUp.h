#pragma once

#include <prim/seadSafeString.h>
#include "Game/UI/uiDurationTimer.h"
#include "Game/UI/uiPauseMenuDataMgr.h"
#include "Game/UI/uiScreenEx.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/System/UI/euiLayoutEx.h"

namespace ksys::res {
class Handle;
}

namespace sead {
class Heap;
}

namespace uking::ui {

/// Layout of the part of nn::ui2d::Material that holds the material's texture map. The
/// NintendoSDK header does not expose the material's texture map.
class PickUpWinMaterial {
public:
    u8 _0[0x18];
    nn::ui2d::TexMap* mTexMap;  // 0x18
};
KSYS_CHECK_SIZE_NX150(PickUpWinMaterial, 0x20);

inline nn::ui2d::TexMap*& materialTexMap(nn::ui2d::Material* material) {
    return reinterpret_cast<PickUpWinMaterial*>(material)->mTexMap;
}

/// The parsed item icon resource stores its texture info at 0x38. The resource class itself has
/// not been decompiled yet, so only the layout is described here.
class PickUpWinIconResource {
public:
    u8 _0[0x38];
    nn::ui2d::TextureInfo mTextureInfo;  // 0x38
};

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
