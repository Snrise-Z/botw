#pragma once

#include <prim/seadDelegate.h>
#include <prim/seadSafeString.h>
#include "Game/UI/uiCheckAnimPart.h"
#include "Game/UI/uiMessageGetGearPart.h"
#include "Game/UI/uiNumberPart.h"
#include "Game/UI/uiScreenEx.h"
#include "KingSystem/Resource/resHandle.h"
#include "KingSystem/System/UI/euiAnimator.h"
#include "KingSystem/System/UI/euiAnimatorSet.h"
#include "KingSystem/System/UI/euiLetterAnimControl.h"
#include "KingSystem/System/UI/euiMessageString.h"
#include "KingSystem/System/UI/uiTagProcessor.h"
#include "KingSystem/Utils/Types.h"

namespace eui {
class PictureEx;
}  // namespace eui

namespace ksys::act {
struct ActorTag;
}  // namespace ksys::act

namespace sead {
class Heap;
}  // namespace sead

namespace uking::ui {

enum class PouchItemType;

/// The "get item" window that describes an item the player just received.
class ScreenMessageGet : public ScreenEx {
    SEAD_RTTI_OVERRIDE(ScreenMessageGet, ScreenEx)

public:
    ScreenMessageGet();
    ~ScreenMessageGet() override;

    void initializeImpl(sead::Heap* heap) override;
    // The remaining overrides are declared (not implemented yet) so that the vtable slots point at
    // the screen's own functions rather than at the ScreenEx placeholders.
    void doBuildLayout_(const sead::SafeStringBase<char>& name,
                        nn::ui2d::ResourceAccessor* accessor) override;
    void onOpenStart() override;
    void onOpenEnd() override;
    void onCloseStart() override;
    void onCloseEnd() override;
    void onUpdate() override;
    void doDraw_(const eui::DrawInfoEx::RenderBufferInfo* info) override;
    bool isEnableControl() const override;

    /// Fills in the gear part and number part that display the stats of the item received by the
    /// "get item" demo.
    void setupGetItemMessageStats(MessageGetGearPart* gear_part, NumberPart* number_part,
                                  const PouchItem* item, const sead::SafeString& name,
                                  PouchItemType type);
    /// Refreshes the comparison values shown next to the item's stats after the equipment
    /// changed.
    void refreshItemStatCompare();

    const char* getLayoutName_() const override;
    ksys::ui::TagProcessor* doCreateTagProcessor_(sead::Heap* heap) override;

private:
    /// Resolves a cook effect tag to its localized name or description.
    bool handleCookEffectTag(ksys::act::ActorTag* tag, eui::MessageString* message);

    eui::AnimatorSet* mOpenAnimatorSet = nullptr;  // 0x3610
    eui::AnimatorSet* mInAnimatorSet = nullptr;    // 0x3618
    eui::Animator* mParamNumAnimator = nullptr;    // 0x3620
    eui::Animator* mStateAnimator = nullptr;       // 0x3628
    eui::Animator* mLoopSAnimator = nullptr;       // 0x3630
    eui::Animator* mLoopLAnimator = nullptr;       // 0x3638
    eui::LayoutEx* mABtnLayout = nullptr;          // 0x3640
    eui::Animator* mDecideOutAnimator = nullptr;   // 0x3648

    bool mABtnOpen = false;          // 0x3650
    bool mIsHeroSoulOrSeal = false;  // 0x3651

    ksys::res::Handle* mIconHandle = nullptr;  // 0x3658
    eui::PictureEx* mIcon00;                   // 0x3660
    eui::PictureEx* mIcon01;                   // 0x3668

    NumberPart mNumberPart0;                   // 0x3670
    MessageGetGearPart* mGearPart0;            // 0x36a0
    eui::LetterAnimControl* mCaptionControl0;  // 0x36a8
    NumberPart mNumberPart1;                   // 0x36b0
    MessageGetGearPart* mGearPart1;            // 0x36e0
    eui::LetterAnimControl* mCaptionControl1;  // 0x36e8

    sead::FixedSafeString<64> mItemStatText;  // 0x36f0
    s32 mCookEffectId = -1;                   // 0x3748
    s32 mCookEffectLevel = 1;                 // 0x374c

    sead::Delegate2R<ScreenMessageGet, ksys::act::ActorTag*, eui::MessageString*, bool> mHandleTag{
        this, &ScreenMessageGet::handleCookEffectTag};  // 0x3750

    s32 mCompareValue = -1;                      // 0x3770
    s32 mCompareMin = 0;                         // 0x3774
    s32 mCompareMax = 0;                         // 0x3778
    sead::FixedSafeString<64> mStatCompareText;  // 0x3780

    u32 mCheckAnimCount = 0;               // 0x37d8
    CheckAnimPart* mCheckAnims = nullptr;  // 0x37e0
};
KSYS_CHECK_SIZE_NX150(ScreenMessageGet, 0x37e8);

}  // namespace uking::ui
