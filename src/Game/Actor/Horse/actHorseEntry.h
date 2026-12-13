#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// One of the player's registered horse records, as stored in the game data.
struct HorseEntry {
    // 0x00
    const char* actor_name = sead::SafeString::cEmptyString.cstr();
    // 0x08
    const char* user_name = sead::SafeString::cEmptyString.cstr();
    // 0x10
    const char* reins_name = sead::SafeString::cEmptyString.cstr();
    // 0x18
    const char* saddle_name = sead::SafeString::cEmptyString.cstr();
    // 0x20
    const char* mane_name = sead::SafeString::cEmptyString.cstr();
    // 0x28
    const char* amiibo_uid_hash = sead::SafeString::cEmptyString.cstr();
    // 0x30
    f32 familiarity = -1.0f;
    // 0x34
    s32 collar_type = -1;
    // 0x38
    s32 foot_type = -1;
    // 0x3c
    s32 ride_time_sec = 0;
    // 0x40: how the horse died, if it is a dead horse record.
    s32 dead_cause = -1;
    // 0x44
    bool is_familiarity_checked = false;
};
KSYS_CHECK_SIZE_NX150(HorseEntry, 0x48);

/// Reads the dead horse record with the given index from the save data.
bool readDeadHorseEntry(HorseEntry* entry, s32 index);
/// Reads the dead horse record with the given index from the actor parameters.
bool readDeadHorseEntryFromGameData(HorseEntry* entry, s32 index);

}  // namespace uking::act
