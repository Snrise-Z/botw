#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace eui {
class Animator;
class LayoutEx;
}  // namespace eui

namespace uking::ui {

class ItemSpIconPart;

/// The list of special icon parts (cooking effect icons) shown next to an item.
class ItemSpIconListPart {
public:
    ItemSpIconListPart();
    virtual ~ItemSpIconListPart();

    void init(eui::LayoutEx* layout, sead::Heap* heap);

private:
    eui::LayoutEx* mLayout = nullptr;     // 0x08
    u8 _10[8] = {};                       // 0x10
    eui::Animator* mGaugeAnim = nullptr;  // 0x18
    eui::Animator* mTypeAnim = nullptr;   // 0x20
    sead::Buffer<ItemSpIconPart> mIcons;  // 0x28
};
KSYS_CHECK_SIZE_NX150(ItemSpIconListPart, 0x38);

}  // namespace uking::ui
