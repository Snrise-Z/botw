#include "Game/Amiibo/amiiboHistory.h"

#include <prim/seadStringUtil.h>
#include "Game/Amiibo/amiiboUtil.h"

namespace uking {

AmiiboHistoryEntry::AmiiboHistoryEntry() {
    mName = sead::SafeString("");
    mCharacterId = AmiiboCharacterId(AmiiboCharacterId::None);
    mAmiiboId = AmiiboId(0x1869f);
    mUseCount = 0;
}

// NON_MATCHING: the compiler materializes the return value directly on both the success and the
// failure paths, while the original merged them into one shared epilogue that ANDs the token-count
// result with a validity flag; the generated code is otherwise identical. Semantically the same.
bool AmiiboHistoryEntry::fromString(const sead::SafeString& str) {
    sead::SafeString delimiter("_");
    s32 token_index = 0;
    auto it = str.tokenBegin(delimiter);
    const auto end = str.tokenEnd(delimiter);
    for (; end != it; ++it, ++token_index) {
        switch (token_index) {
        case 0:
            it.get(&mName);
            break;
        case 1: {
            s32 value = AmiiboCharacterId::None;
            sead::FixedSafeString<16> buffer;
            it.get(&buffer);
            if (!sead::StringUtil::tryParseS32(&value, buffer,
                                               sead::StringUtil::CardinalNumber::BaseAuto))
                return false;
            mCharacterId = amiiboCharacterIdToEnumIndex(value);
            break;
        }
        case 2: {
            s32 value = 0x1869f;
            sead::FixedSafeString<16> buffer;
            it.get(&buffer);
            if (!sead::StringUtil::tryParseS32(&value, buffer,
                                               sead::StringUtil::CardinalNumber::BaseAuto))
                return false;
            mAmiiboId = amiiboNumberToEnumIndex(value);
            break;
        }
        case 3: {
            s32 value = 0;
            sead::FixedSafeString<16> buffer;
            it.get(&buffer);
            if (!sead::StringUtil::tryParseS32(&value, buffer,
                                               sead::StringUtil::CardinalNumber::BaseAuto))
                return false;
            mUseCount = value;
            break;
        }
        }
    }
    return token_index == 4;
}

}  // namespace uking
