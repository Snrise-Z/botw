#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"

namespace uking::ui {

class PouchItem;

/// An equipment change that the pause menu applies when the player leaves it.
struct PendingEquipmentChange {
    PouchItem* mItem = nullptr;  // 0x00
    bool mPerformed = false;     // 0x08
};
KSYS_CHECK_SIZE_NX150(PendingEquipmentChange, 0x10);

}  // namespace uking::ui
