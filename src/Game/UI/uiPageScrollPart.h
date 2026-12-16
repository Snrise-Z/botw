#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace eui {
class Animator;
class LayoutEx;
}  // namespace eui

namespace uking::ui {

/// Scrolls through the pause menu's category tabs and shows the number of pages.
class PageScrollPart {
public:
    virtual ~PageScrollPart();

    void init(eui::LayoutEx* layout);
    void setPage(s32 pageCount);

private:
    eui::LayoutEx* mLayout = nullptr;       // 0x08
    eui::Animator* mPageNumAnim = nullptr;  // 0x10
    eui::Animator* mScrollAnim = nullptr;   // 0x18
    f32 mPageNumStep = 0;                   // 0x20
    f32 mScrollStep = 0;                    // 0x24
    s32 mPageCount = 0;                     // 0x28
};
KSYS_CHECK_SIZE_NX150(PageScrollPart, 0x30);

}  // namespace uking::ui
