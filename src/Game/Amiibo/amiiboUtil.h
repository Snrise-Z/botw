#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>
#include "Game/Amiibo/amiiboEnum.h"
#include "Game/Amiibo/amiiboHistory.h"

namespace uking {

/// Converts a raw amiibo character id to the index of the amiibo series it belongs to.
AmiiboSeriesId amiiboCharacterIdToSeriesIndex(const AmiiboCharacterId& character_id);

/// Converts a raw amiibo character id to a character id enum value. Ids the game does not know
/// about are mapped to AmiiboCharacterId::None.
AmiiboCharacterId amiiboCharacterIdToEnumIndex(s32 character_id);

/// Converts an amiibo numbering id to an amiibo id enum value. Ids the game does not know about
/// are mapped to the "none" amiibo id.
AmiiboId amiiboNumberToEnumIndex(s32 number);

/// Builds the string an amiibo history entry is stored as:
/// "<name>_<character id>_<amiibo id>_<times used today>".
void generateAmiiboHistoryEntryString(sead::BufferedSafeString* out,
                                      const AmiiboHistoryEntry& entry);

}  // namespace uking
