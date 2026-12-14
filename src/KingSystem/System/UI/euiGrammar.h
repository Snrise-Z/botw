#pragma once

#include <basis/seadTypes.h>
#include <prim/seadStringBuilder.h>
#include "KingSystem/System/UI/euiMessageString.h"
#include "KingSystem/Utils/Types.h"
#include "KingSystem/Utils/seadMessageSetBase.h"

namespace eui {

/// Selects localized word forms based on the grammar tags embedded in a message.
class Grammar {
public:
    /// The grammatical attributes that may be attached to a word. Each entry is an index into the
    /// corresponding info structure, or 0xff when the word does not use that grammar feature.
    struct WordAttr {
        u8 mGender;    // 0x00
        u8 mCount;     // 0x01
        u8 mPatchim;   // 0x02
        u8 mIsPlural;  // 0x03
    };
    KSYS_CHECK_SIZE_NX150(WordAttr, 0x4);

    /// The gender-specific word forms of a gender tag.
    struct GenderInfo {
        MessageString mMasculine;  // 0x00
        MessageString mFeminine;   // 0x10
        MessageString mNeuter;     // 0x20
    };
    KSYS_CHECK_SIZE_NX150(GenderInfo, 0x30);

    /// The plural word forms of a count tag.
    struct CountInfo {
        MessageString mSingular;  // 0x00
        MessageString mFew;       // 0x10
        MessageString mMany;      // 0x20
    };
    KSYS_CHECK_SIZE_NX150(CountInfo, 0x30);

    /// The two word forms that are picked according to whether the word ends with a final
    /// consonant (patchim).
    struct PatchimInfo {
        u8 mIsSinoKorean;               // 0x00
        MessageString mWithPatchim;     // 0x08
        MessageString mWithoutPatchim;  // 0x18
    };
    KSYS_CHECK_SIZE_NX150(PatchimInfo, 0x28);

    static void setWordAttrFromTag(WordAttr* attr, const sead::MessageSet<char16_t>::TagInfo& tag);
    static bool findWordAttrTag(WordAttr* attr, const MessageString& message);
    static int getWordAttrCount(int count);
    static void setGenderInfoFromTag(GenderInfo* info,
                                     const sead::MessageSet<char16_t>::TagInfo& tag);
    static void setCountInfoFromTag(CountInfo* info,
                                    const sead::MessageSet<char16_t>::TagInfo& tag);
    static void setPatchimInfoFromTag(PatchimInfo* info,
                                      const sead::MessageSet<char16_t>::TagInfo& tag);
    static s32 formatNumberWithDelimiter(sead::StringBuilderBase<char>* out, u64 value);
    static bool isStringEndWithPatchim(const char16_t* str, u32 length, bool is_sino_korean);
};

}  // namespace eui
