#pragma once

#include <container/seadBuffer.h>
#include <container/seadPtrArray.h>
#include <prim/seadSafeString.h>
#include "Game/UI/uiScreenEx.h"
#include "KingSystem/Utils/Types.h"

namespace eui {
class Animator;
class LayoutEx;
}  // namespace eui

namespace sead {
class Heap;
}  // namespace sead

namespace uking::ui {

/// The fade status screen. It shows the player's hearts and stamina together with the DLC and
/// completion counters when the screen fades in.
class ScreenFadeStatus : public ScreenEx {
    SEAD_RTTI_OVERRIDE(ScreenFadeStatus, ScreenEx)

public:
    ScreenFadeStatus();
    ~ScreenFadeStatus() override;

    void initializeImpl(sead::Heap* heap) override;
    void onOpenStart() override;

    const char* getLayoutName_() const override;
    bool isPlayPartsInOut_() const override;

public:
    /// A DLC/completion entry that is represented by a parts layout and an animation.
    struct AncientInfo {
        f32 stopFrame;                // 0x00
        u32 _4;                       // 0x04
        sead::SafeString clearFlag;   // 0x08
        sead::SafeString objectName;  // 0x18
    };

    /// The layout and animation used to display one of the status entries.
    struct TexPatternAnim {
        eui::LayoutEx* mLayout;    // 0x00
        eui::Animator* mAnimator;  // 0x08
    };

    struct Config {
        // The original constructor initialises ~30 fields in this region (f32 defaults,
        // 0x7f7fffff sentinels and more). None of them is read by the decompiled code yet, so
        // the values are not reproduced and the blob stays zero-initialised here.
        u8 _0[0x158];                                            // 0x000
        sead::SafeString mLayoutName{"FadeStatus_00"};           // 0x158
        sead::Buffer<AncientInfo> mAncients{mAncientInfoArray};  // 0x168
        // In the original layout this hole is where the block-scope "TexPattern"
        // animation-name strings (and their initialisation guards) used by initializeImpl sit;
        // the ancients array proper starts at 0x198.
        u8 _178[0x20];  // 0x178
        AncientInfo mAncientInfoArray[4]{
            // 0x198
            {3.0f, 0, "Clear_RemainsWind", "Obj_HeroSoul_Rito"},
            {2.0f, 0, "Clear_RemainsElectric", "Obj_HeroSoul_Gerudo"},
            {0.0f, 0, "Clear_RemainsFire", "Obj_HeroSoul_Goron"},
            {1.0f, 0, "Clear_RemainsWater", "Obj_HeroSoul_Zora"},
        };
    };
    KSYS_CHECK_SIZE_NX150(Config, 0x238);

private:
    eui::Animator* mHeartAnimator = nullptr;           // 0x3610
    eui::Animator* mStaminaAnimator = nullptr;         // 0x3618
    sead::FixedPtrArray<AncientInfo, 4> mAncients;     // 0x3620
    eui::LayoutEx* mDLCLayout = nullptr;               // 0x3650
    sead::Buffer<TexPatternAnim> mAncientTexPatterns;  // 0x3658
    sead::Buffer<TexPatternAnim> mNumTexPatterns;      // 0x3668
};
KSYS_CHECK_SIZE_NX150(ScreenFadeStatus, 0x3678);

[[gnu::visibility("hidden")]] extern ScreenFadeStatus::Config sConfig;

}  // namespace uking::ui
