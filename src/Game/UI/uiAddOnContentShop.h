#pragma once

#include "KingSystem/Utils/Types.h"

namespace uking::ui {

/// The DLC / "eShop" panel of the pause menu's save screen. It handles opening the eShop and
/// buying downloadable content. Not decompiled in full yet; only the interface used by the
/// already decompiled parts is declared.
class AddOnContentShop {
public:
    AddOnContentShop();
    virtual ~AddOnContentShop();

    /// Runs one frame of the panel's update.
    void update();

private:
    // The panel's own fields have not been decompiled yet.
    u8 _8[0x98];  // 0x08
};
KSYS_CHECK_SIZE_NX150(AddOnContentShop, 0xa0);

}  // namespace uking::ui
