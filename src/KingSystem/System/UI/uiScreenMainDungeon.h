#pragma once

#include <prim/seadSafeString.h>
#include "KingSystem/System/UI/euiLayoutEx.h"
#include "KingSystem/System/UI/euiMessageString.h"
#include "KingSystem/System/UI/uiScreenBaseEx.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::ui {

class TagProcessor;

// NON_MATCHING: the constructor, destructor and the related thunks/deleting destructor install the
// secondary vtables at different offsets inside the vtable group because the base classes do not
// declare their full virtual function set yet; the constructor also schedules the state
// initialisation at a different point. The stored values are identical.
class ScreenMainDungeon : public ScreenBaseEx {
    SEAD_RTTI_OVERRIDE(ScreenMainDungeon, ScreenBaseEx)

public:
    ScreenMainDungeon();
    ~ScreenMainDungeon() override;

    TagProcessor* doCreateTagProcessor_(sead::Heap* heap) override;

private:
    s32 mState1;  // 0x300
    s32 mState2;  // 0x304
    s32 _308;     // 0x308

    eui::MessageString mMessage;                 // 0x310
    sead::FixedSafeString<256> mMessageText;     // 0x320
    sead::FixedSafeString<256> mMessageSubText;  // 0x438

    eui::MessageString mTitle;                 // 0x550
    sead::FixedSafeString<256> mTitleText;     // 0x560
    sead::FixedSafeString<256> mTitleSubText;  // 0x678

    eui::MessageString mLocationName;                 // 0x790
    sead::FixedSafeString<256> mLocationNameText;     // 0x7a0
    sead::FixedSafeString<256> mLocationNameSubText;  // 0x8b8

    eui::LayoutEx* mMessageLayout = nullptr;             // 0x9d0
    eui::LayoutEx* mTitleLayout = nullptr;               // 0x9d8
    eui::LayoutEx* mLocationNameLayout = nullptr;        // 0x9e0
    TagProcessor* mTagProcessor = nullptr;               // 0x9e8
    nn::ui2d::Pane* mMessageCapturePane1 = nullptr;      // 0x9f0
    nn::ui2d::Pane* mMessageCapturePane2 = nullptr;      // 0x9f8
    nn::ui2d::Pane* mTitleCapturePane = nullptr;         // 0xa00
    nn::ui2d::Pane* mLocationNameCapturePane = nullptr;  // 0xa08
};
KSYS_CHECK_SIZE_NX150(ScreenMainDungeon, 0xa10);

}  // namespace ksys::ui
