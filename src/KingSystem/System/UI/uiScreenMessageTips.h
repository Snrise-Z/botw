#pragma once

#include <container/seadPtrArray.h>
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
    sead::PtrArray<Control> mSomeArray;  // 0x300
    u8 _310 = 0;                         // 0x310
    MessageTipsControl mControl;         // 0x318
    u64 _3a8;                            // 0x3a8
    u64 _3b0;                            // 0x3b0
};

KSYS_CHECK_SIZE_NX150(ScreenMessageTips, 0x3b8);

}  // namespace ksys::ui
