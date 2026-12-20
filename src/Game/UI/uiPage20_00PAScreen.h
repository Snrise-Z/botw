#pragma once

#include <basis/seadTypes.h>

#include "Game/UI/uiPartBase.h"
#include "KingSystem/Utils/Types.h"

namespace eui {
class LayoutEx;
}  // namespace eui

namespace uking::ui {

/// One page of the pause menu's pouch. Not decompiled yet; only the parts that the pause menu
/// itself needs are declared here.
class Page20_00PAScreen : public PartBase {
public:
    NN_RUNTIME_TYPEINFO(PartBase)

    /// Initialises the item slots, starting from the button with the given tag.
    void initPouchItemSlots(s32 baseTag);
};

}  // namespace uking::ui
