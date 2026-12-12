#pragma once

#include "KingSystem/System/UI/uiScreenBaseEx.h"

namespace ksys::ui {

class ScreenMessageDialog : public ScreenBaseEx {
    SEAD_RTTI_OVERRIDE(ScreenMessageDialog, ScreenBaseEx)

public:
    /// Updates the stock count and trade item state shown by the dialog.
    void setPlacedItemStockNum(bool placed, s32 num);

    s32 getTradeItemNum() const { return mTradeItemNum; }

    // The remaining members of the class have not been decompiled yet.
private:
    u8 _8[0x738 - sizeof(ScreenBaseEx)];
    s32 mPlacedItemStockNum;  // 0x738
    s32 mTradeItemNum;        // 0x73c
};

/// Returns the currently active message dialog screen, or nullptr if there is none.
ScreenMessageDialog* getSomeMessageSpStuff();

}  // namespace ksys::ui
