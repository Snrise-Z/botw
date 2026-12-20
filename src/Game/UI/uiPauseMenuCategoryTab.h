#pragma once

#include "Game/UI/uiGuideStatePart.h"
#include "Game/UI/uiIconAnimPart.h"
#include "Game/UI/uiPageScrollPart.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ui {

/// A category tab of the pause menu.
struct PauseMenuCategoryTab {
    IconAnimPart mIconAnimPart;      // 0x00
    PageScrollPart mPageScrollPart;  // 0x18
    GuideStatePart mGuideStatePart;  // 0x48
};
KSYS_CHECK_SIZE_NX150(PauseMenuCategoryTab, 0x80);

}  // namespace uking::ui
