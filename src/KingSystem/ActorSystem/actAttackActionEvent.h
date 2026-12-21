#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::act {

/// The result of ActorWeapons::forestGiantStuff: the name of the action event that should be
/// emitted for the actor's attack, together with the side index it was selected with.
struct AttackActionEvent {
    /* 0x00 */ sead::FixedSafeString<32> name;
    /// The side index the event was selected with (see uking::act::getNeckSideIndexMatch); 0 if
    /// no event was found.
    /* 0x38 */ u8 side_index = 0;
};
// The string is 0x38 bytes and the side index is stored at 0x38, so the struct is padded to
// 0x40.
KSYS_CHECK_SIZE_NX150(AttackActionEvent, 0x40);

}  // namespace ksys::act
