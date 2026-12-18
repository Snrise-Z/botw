#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>

#include "KingSystem/Ecosystem/ecoSystem.h"

namespace uking {

class AutoPlacement;

/// Parses the leading decimal number of @a str into @a out.
void parseDecimalFloatString(f32* out, const sead::SafeString& str);

/// Splits @a str on colons and writes at most three parts into @a out. Splitting stops once a
/// colon is found at @a end.
void splitColonSeparatedNames(sead::FixedSafeString<64>* out, const sead::SafeString& str, s32 end);

/// Spawns a dragon if the actor name refers to one. Returns true if it handled the spawn.
bool spawnDragon(bool is_near, const sead::SafeString& name, const sead::Matrix34f& mtx,
                 AutoPlacement* placement);

/// Looks up the actor of the eco area item that may appear at @a pos.
ksys::eco::AreaItem* findEcoAreaItemAtPos(ksys::eco::AreaItemSet* out, const sead::Vector3f& pos,
                                          const sead::SafeString& name);

/// Picks a weighted weapon entry for the given eco area item.
s32 pickRandomWeightedEntryByItemUse(ksys::eco::AreaItem* item, s32 item_use);

/// Splits the comma separated name list of a weapon into the given output strings.
/// Returns false if the item is missing or @a index is out of range.
bool splitCommaSeparatedNames(sead::FixedSafeString<64>* out, ksys::eco::AreaItem* item, s32 index);

/// Returns the names of the horse the player is currently riding.
void getRideHorseName(sead::FixedSafeString<64>* out, const sead::SafeString& unit_name);

}  // namespace uking

namespace uking::act {

/// Selects the name and weapon of a Yiga assassin spawning from @a name.
bool selectYigaAssassinNameAndWeapon(const sead::SafeString& name, sead::SafeString& out,
                                     bool is_near, const char* fallback_weapon);

}  // namespace uking::act
