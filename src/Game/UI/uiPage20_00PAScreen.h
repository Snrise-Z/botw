#pragma once

#include <basis/seadTypes.h>
#include <container/seadSafeArray.h>

#include "Game/UI/uiItemSlotPart.h"
#include "Game/UI/uiPartBase.h"
#include "Game/UI/uiTextureSlotArray.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ui {

enum class PouchCategory;
PouchCategory getPouchTabCategory(s32 tab);
void setPartButtonEnabled(ItemSlotPart* slot, bool disabled, bool animate);

/// One of the pause menu's reusable twenty-button pouch pages.
class Page20_00PAScreen : public PartBase {
public:
    NN_RUNTIME_TYPEINFO(PartBase)

    /// Initialises the item slots, starting from the button with the given tag.
    void initPouchItemSlots(s32 baseTag);
    void resetPouchTabIndex();
    void setSlotHasItem(s32 slot, bool has_item);
    void refreshSlotEquippedMarks();
    s32 getLocalSlotIndex(s32 button_tag) const;
    s32 getTabSlotIndex(s32 button_tag) const;
    void setSlotButtonEnabled(s32 slot, bool disabled);
    void setSlotEquippedMark(s32 slot, bool equipped);

private:
    static constexpr s32 NumSlots = 20;
    bool containsButtonTag(s32 tag) const;

    s32 mPouchTabIndex;                              // 0x130
    s32 mFirstButtonTag;                             // 0x134
    sead::SafeArray<ItemSlotPart, NumSlots> mSlots;  // 0x138
    sead::SafeArray<s32, NumSlots> mTabSlotIndices;  // 0xc78
    TextureSlotArray mTextureSlots;                  // 0xcc8
};
KSYS_CHECK_SIZE_NX150(Page20_00PAScreen, 0xd98);

}  // namespace uking::ui
