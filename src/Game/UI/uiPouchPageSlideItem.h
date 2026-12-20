#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>

#include "Game/UI/uiPaneSlideItemMaybe.h"
#include "KingSystem/Utils/Types.h"

namespace nn::ui2d {
class Pane;
}  // namespace nn::ui2d

namespace uking::ui {

/// A pouch page of the pause menu: the slide item that moves it and the panes it is made of.
struct PouchPageSlideItem {
    PaneSlideItemMaybe mSlideItem;         // 0x00
    sead::Buffer<nn::ui2d::Pane*> mPanes;  // 0x28
    s32 mNumPanes = 0;                     // 0x38
    u32 _3c = 0;                           // 0x3c
};
KSYS_CHECK_SIZE_NX150(PouchPageSlideItem, 0x40);

}  // namespace uking::ui
