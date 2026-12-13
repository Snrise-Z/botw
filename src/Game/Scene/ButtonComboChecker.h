#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"

namespace uking {

/// Tracks button sequences ("combos") entered by the player.
class ButtonComboChecker {
public:
    ButtonComboChecker();
    virtual ~ButtonComboChecker();

private:
    void* _8 = nullptr;  // 0x08
    s32 _10 = -1;        // 0x10
    u32 _14 = 0;         // 0x14
    u16 _18 = 0;         // 0x18
    u8 _1a[0x16];        // 0x1a
};
KSYS_CHECK_SIZE_NX150(ButtonComboChecker, 0x30);

}  // namespace uking
