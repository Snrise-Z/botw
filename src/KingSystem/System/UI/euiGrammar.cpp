#include "KingSystem/System/UI/euiGrammar.h"

namespace eui {

void Grammar::setWordAttrFromTag(WordAttr* attr, const sead::MessageSet<char16_t>::TagInfo& tag) {
    attr->mGender = tag.data[0];
    attr->mCount = tag.data[1];
    attr->mPatchim = tag.data[2];
    attr->mIsPlural = tag.data[3];
}

bool Grammar::findWordAttrTag(WordAttr* attr, const MessageString& message) {
    const char16_t* str = message.mString;
    if (!str || message.mLength < 1)
        return false;

    const char16_t* end = str + message.mLength;
    const char16_t* cur = str;
    do {
        u16 c = *cur;
        if ((c | 1) != 0xf) {
            ++cur;
            continue;
        }

        const sead::MessageSet<char16_t>::TagInfo* tag;
        if (c == 0xe) {
            const u8* next = reinterpret_cast<const u8*>(cur) + cur[3];
            tag = reinterpret_cast<const sead::MessageSet<char16_t>::TagInfo*>(cur);
            cur = reinterpret_cast<const char16_t*>(next + 8);
        } else if (c == 0xf) {
            tag = reinterpret_cast<const sead::MessageSet<char16_t>::TagInfo*>(cur);
            cur += 3;
        } else {
            tag = nullptr;
        }

        if (tag->code == 0xc9 && tag->type == 0) {
            setWordAttrFromTag(attr, *tag);
            return true;
        }
    } while (cur < end);

    return false;
}

// NON_MATCHING: identical logic; the compiler strength-reduces the payload cursor differently
// (base pointer plus offset vs an advanced pointer) and stores the tag guard in a different
// register. The read addresses and string lengths are the same.
void Grammar::setGenderInfoFromTag(GenderInfo* info,
                                   const sead::MessageSet<char16_t>::TagInfo& tag) {
    const u8* data = tag.data;
    u16 len0 = *reinterpret_cast<const u16*>(data);
    info->mMasculine = MessageString(len0 >> 1, reinterpret_cast<const char16_t*>(data + 2));

    u16 len1 = *reinterpret_cast<const u16*>(data + len0 + 2);
    info->mFeminine = MessageString(len1 >> 1, reinterpret_cast<const char16_t*>(data + len0 + 4));

    u16 len2 = *reinterpret_cast<const u16*>(data + len0 + len1 + 4);
    info->mNeuter =
        MessageString(len2 >> 1, reinterpret_cast<const char16_t*>(data + len0 + len1 + 6));
}

// NON_MATCHING: identical logic; only the payload cursor strength reduction and register
// allocation differ from the original.
void Grammar::setCountInfoFromTag(CountInfo* info, const sead::MessageSet<char16_t>::TagInfo& tag) {
    const u8* data = tag.data;
    u16 len0 = *reinterpret_cast<const u16*>(data);
    info->mSingular = MessageString(len0 >> 1, reinterpret_cast<const char16_t*>(data + 2));

    u16 len1 = *reinterpret_cast<const u16*>(data + len0 + 2);
    info->mFew = MessageString(len1 >> 1, reinterpret_cast<const char16_t*>(data + len0 + 4));

    u16 len2 = *reinterpret_cast<const u16*>(data + len0 + len1 + 4);
    info->mMany =
        MessageString(len2 >> 1, reinterpret_cast<const char16_t*>(data + len0 + len1 + 6));
}

// NON_MATCHING: identical logic; only register allocation and instruction selection differ.
void Grammar::setPatchimInfoFromTag(PatchimInfo* info,
                                    const sead::MessageSet<char16_t>::TagInfo& tag) {
    info->mIsSinoKorean = tag.type == 8;

    const u8* data = tag.data;
    u16 len0 = *reinterpret_cast<const u16*>(data);
    info->mWithPatchim = MessageString(len0 >> 1, reinterpret_cast<const char16_t*>(data + 2));

    u16 len1 = *reinterpret_cast<const u16*>(data + len0 + 2);
    info->mWithoutPatchim =
        MessageString(len1 >> 1, reinterpret_cast<const char16_t*>(data + len0 + 4));
}

// NON_MATCHING: identical logic; the tag-skipping loop is laid out with fewer basic blocks and
// the whitespace and digit tests use equivalent instruction selections, so only the block layout,
// register allocation and instruction scheduling differ.
bool Grammar::isStringEndWithPatchim(const char16_t* str, u32 length, bool is_sino_korean) {
    u32 last = 0;
    if (length != 0) {
        const char16_t* end = str + length;
        do {
            u16 c = *str;
            if ((c | 1) == 0xf) {
                if (c == 0xf) {
                    str += 3;
                } else {
                    str = reinterpret_cast<const char16_t*>(reinterpret_cast<const u8*>(str) +
                                                            str[3] + 8);
                }
            } else if (c <= 0x20 && ((1ull << c) & 0x100002400) != 0) {
                str += 1;
            } else if (c == 0x3000) {
                str += 1;
            } else {
                last = c;
                str += 1;
            }
        } while (str < end);
    }

    if (static_cast<u16>(last) == 0)
        return false;

    // Hangul syllables have a final consonant unless they are one of the vowel-ending forms.
    if (((last + 0x5400) >> 2 & 0x3fff) <= 0xae8) {
        int type = static_cast<int>(last - 0xac00) % 0x1c;
        return (type != 0) & ((type != 8) | !is_sino_korean);
    }

    // For digits the final consonant depends on how the number is read.
    if (static_cast<u16>(last - 0x30) < 0xa || static_cast<u16>(last + 0xf0) < 0xa) {
        int digit = static_cast<int>(last) + (static_cast<u16>(last) < 0x3a ? -0x30 : -0xff10);
        if (is_sino_korean) {
            if (digit >= 7)
                return false;
            return ((0x49 >> digit) & 1) != 0;
        }
        digit -= 2;
        if (digit >= 8)
            return true;
        return ((0x72 >> digit) & 1) != 0;
    }

    return true;
}

}  // namespace eui
