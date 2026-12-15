#include "KingSystem/System/UI/euiMessageString.h"

namespace eui {

MessageString::MessageString() : mString(nullptr), mLength(0) {}

MessageString::MessageString(s32 index, const char16_t* str) : mString(str), mLength(index) {}

MessageString::MessageString(const sead::SafeStringBase<char16_t>& string) {
    mString = string.cstr();
    mLength = string.calcLength();
}

MessageString::MessageString(const MessageString& other)
    : mString(other.mString), mLength(other.mLength) {}

MessageString& MessageString::operator=(const MessageString& other) {
    mString = other.mString;
    mLength = other.mLength;
    return *this;
}

}  // namespace eui

namespace eui {

// The two escaping characters are tested in the opposite order and the byte difference is
// divided without the original's signed rounding; the parsed tags are identical.
// NON_MATCHING: escape test order and pointer-difference scaling differ.
void ProcessMessageAppTag(const MessageString& message,
                          sead::IDelegate1<const sead::MessageSet<char16_t>::TagInfo*>* delegate) {
    const char16_t* str = message.mString;
    if (str == nullptr)
        return;

    const s32 length = message.mLength;
    if (length < 1)
        return;

    for (s32 i = 0; i < length;) {
        const char16_t* p = str + i;
        const u16 c = *p;
        if ((c | 1) != 0xf) {
            ++i;
            continue;
        }

        const sead::MessageSet<char16_t>::TagInfo* tag;
        const char16_t* next;
        if (c == 0xf) {
            tag = reinterpret_cast<const sead::MessageSet<char16_t>::TagInfo*>(p);
            next = p + 3;
        } else if (c == 0xe) {
            tag = reinterpret_cast<const sead::MessageSet<char16_t>::TagInfo*>(p);
            next =
                reinterpret_cast<const char16_t*>(reinterpret_cast<const u8*>(p) + tag->length + 8);
        } else {
            tag = nullptr;
            next = p;
        }

        if (tag->code > 1)
            delegate->invoke(tag);
        i = static_cast<s32>(next - str);
    }
}

}  // namespace eui
