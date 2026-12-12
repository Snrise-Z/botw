#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"

namespace ksys::snd {

/// The boss battle BGM state forwarded to BattleBgmGroup::setBossBgmState.
struct BossBgmState {
    /* 0x00 */ u32 bgm_id;
    /* 0x04 */ u32 damage_state;
    /* 0x08 */ u8 flag_b;
    /* 0x09 */ u8 flag_done;
    /* 0x0c */ u32 flag_a;
};
KSYS_CHECK_SIZE_NX150(BossBgmState, 0x10);

}  // namespace ksys::snd
