#include "Game/Amiibo/amiiboUtil.h"

namespace uking {

AmiiboSeriesId amiiboCharacterIdToSeriesIndex(const AmiiboCharacterId& character_id) {
    return AmiiboSeriesId(static_cast<u16>(character_id.value() >> 8));
}

AmiiboCharacterId amiiboCharacterIdToEnumIndex(s32 character_id) {
    // Only the character ids the game's amiibo data knows about can be represented; any other id
    // is treated as "no amiibo".
    switch (character_id) {
    case AmiiboCharacterId::Link:
    case AmiiboCharacterId::ToonLink:
    case AmiiboCharacterId::Zelda:
    case AmiiboCharacterId::Sheik:
    case AmiiboCharacterId::Ganondorf:
    case AmiiboCharacterId::WolfLink:
    case AmiiboCharacterId::Amiibo012:
    case AmiiboCharacterId::Amiibo013:
    case AmiiboCharacterId::Amiibo014:
    case AmiiboCharacterId::Amiibo015:
    case AmiiboCharacterId::Guardian:
    case AmiiboCharacterId::Bokoblin:
        return AmiiboCharacterId(character_id);
    default:
        return AmiiboCharacterId(AmiiboCharacterId::None);
    }
}

AmiiboId amiiboNumberToEnumIndex(s32 number) {
    // The amiibo that the game has drop tables for, plus the amiibo of the Breath of the Wild
    // series (0x34b to 0x35c, excluding 0x351 and 0x357).
    switch (number) {
    case 0x4:
    case 0xe:
    case 0x16:
    case 0x17:
    case 0x1b:
    case 0x24f:
    case 0x34b:
    case 0x34c:
    case 0x34d:
    case 0x34e:
    case 0x34f:
    case 0x350:
    case 0x352:
    case 0x353:
    case 0x354:
    case 0x355:
    case 0x356:
    case 0x358:
    case 0x359:
    case 0x35a:
    case 0x35b:
    case 0x35c:
        return AmiiboId(number);
    default:
        return AmiiboId(0x1869f);
    }
}

void generateAmiiboHistoryEntryString(sead::BufferedSafeString* out,
                                      const AmiiboHistoryEntry& entry) {
    out->clear();
    out->append(entry.mName);
    out->appendWithFormat("_%d", entry.mCharacterId.value());
    out->appendWithFormat("_%d", entry.mAmiiboId.value());
    out->appendWithFormat("_%d", entry.mUseCount);
}

}  // namespace uking
