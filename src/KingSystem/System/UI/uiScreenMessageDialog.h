#pragma once

#include <prim/seadDelegate.h>
#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/System/UI/euiMessageString.h"
#include "KingSystem/System/UI/uiScreenBaseEx.h"

namespace ksys::act {
struct ActorTag;
}

namespace ksys::ui {

class ScreenMessageDialog : public ScreenBaseEx {
    SEAD_RTTI_OVERRIDE(ScreenMessageDialog, ScreenBaseEx)

public:
    explicit ScreenMessageDialog(bool isTrade);
    ~ScreenMessageDialog() override;

    void doDraw_(const eui::DrawInfoEx::RenderBufferInfo* info) override;
    TagProcessor* doCreateTagProcessor_(sead::Heap* heap) override;

    /// Updates the stock count and trade item state shown by the dialog.
    void setPlacedItemStockNum(bool placed, s32 num);

    s32 getTradeItemNum() const { return mTradeItemNum; }

private:
    void handleActorTag(ksys::act::ActorTag* tag);
    bool getGdtBoolFlagFromMessageTag(ksys::act::ActorTag* tag, bool defaultValue);
    bool handleCookEffectDialogTag(ksys::act::ActorTag* tag, void* something);

    u64 _300 = 0;  // 0x300
    u64 _308 = 0;  // 0x308

    sead::Delegate1<ScreenMessageDialog, ksys::act::ActorTag*> mHandleActorTag{
        this, &ScreenMessageDialog::handleActorTag};  // 0x310

    sead::Delegate2R<ScreenMessageDialog, ksys::act::ActorTag*, bool, bool> mGetGdtBoolFlag{
        this, &ScreenMessageDialog::getGdtBoolFlagFromMessageTag};  // 0x330

    s32 _350 = 10;                     // 0x350
    alignas(8) u8 _358[0x48] = {};     // 0x358
    eui::MessageString mMessage;       // 0x3a0
    sead::FixedSafeString<256> mStr1;  // 0x3b0
    sead::FixedSafeString<256> mStr2;  // 0x4c8

    s32 _5e0 = -1;  // 0x5e0
    s32 _5e4 = 0;   // 0x5e4
    s32 _5e8 = 0;   // 0x5e8
    s32 _5ec = -1;  // 0x5ec

    u8 _5f0[0x128];  // 0x5f0

    u32 _718 = 0;  // 0x718
    u64 _720 = 0;  // 0x720

    ksys::act::BaseProcLink mBaseProcLink;  // 0x728

    s32 mPlacedItemStockNum = -1;  // 0x738
    s32 mTradeItemNum = 0;         // 0x73c

    f32 _740 = 3.0f;  // 0x740
    s32 _744 = 0;     // 0x744

    sead::Delegate2R<ScreenMessageDialog, ksys::act::ActorTag*, void*, bool>
        mHandleCookEffectDialogTag{this, &ScreenMessageDialog::handleCookEffectDialogTag};  // 0x748

    u16 _768 = 0xffff;  // 0x768
    bool mIsTrade;      // 0x76a
    u8 _76b = 0;        // 0x76b
    u8 _76c = 0;        // 0x76c
    u8 _76d = 0;        // 0x76d
    u8 _76e = 0;        // 0x76e
    u8 _76f = 0;        // 0x76f
    u8 _770 = 0;        // 0x770
    u8 _771 = 0;        // 0x771
    u8 _772 = 0;        // 0x772
    u8 _773 = 0;        // 0x773
    u32 _774 = 0;       // 0x774
    u64 _778 = 0;       // 0x778
    f32 _780 = 0;       // 0x780
    f32 _784 = 0;       // 0x784
};

KSYS_CHECK_SIZE_NX150(ScreenMessageDialog, 0x788);

/// Returns the currently active message dialog screen, or nullptr if there is none.
ScreenMessageDialog* getSomeMessageSpStuff();

}  // namespace ksys::ui
