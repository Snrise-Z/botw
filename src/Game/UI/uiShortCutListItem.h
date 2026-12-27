#pragma once

#include "Game/UI/uiShortCutItemIconPart.h"
#include "Game/UI/uiSlideObjectContent.h"
#include "Game/UI/uiTextureSlotArray.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace uking::ui {

/// One slot of the D-pad shortcut list: the item icon, the arrow count and the equip state of
/// the shortcut that the slot holds.
class ShortCutListItem : public SlideObjectContent {
    SEAD_RTTI_OVERRIDE(ShortCutListItem, SlideObjectContent)

public:
    ShortCutListItem();
    ~ShortCutListItem() override;

    void init(sead::Heap* heap) override;
    void update() override;
    void refresh() override;
    void releaseContent() override;
    void onCloseEnd() override;
    void onEnterView() override;
    void onLeaveView() override;

private:
    friend class ShortCutList;

    /// Looks up the slot's icon information on the shortcut screen and shows it.
    void updateSlotIcon();

    ShortCutItemIconPart mIconPart;  // 0x48
    TextureSlotArray mTextureSlots;  // 0xf0
    /// Whether the slot's icon button was already turned on for the current cursor state.
    bool mIsButtonOn = false;  // 0x1c0
};
KSYS_CHECK_SIZE_NX150(ShortCutListItem, 0x1c8);

}  // namespace uking::ui
