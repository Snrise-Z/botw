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

// NON_MATCHING: codegen only. The compiler rotates the loop so that the copy loop re-tests the
// destination capacity instead of falling through to the source-end test, materialises the last
// buffer index inside the failure path instead of up front, and lays out the two escape-character
// tests differently; the same characters are copied and the same terminator and result are
// produced.
bool MessageString::tryMakeTagStrippedString(sead::BufferedSafeStringBase<char16_t>* out) const {
    char16_t* const dst = out->getBuffer();
    const s32 dst_size = out->getBufferSize();
    const char16_t* src = mString;
    const char16_t* const src_end = mString + mLength;

    s32 dst_index = 0;
    bool truncated = true;
    while (dst_index < dst_size) {
        if (src >= src_end) {
            truncated = false;
            break;
        }

        const u16 c = static_cast<u16>(*src);
        if ((c | 1) == 0xf) {
            if (c == 0xf) {
                src += 3;
            } else {
                const auto* tag = reinterpret_cast<const sead::MessageSet<char16_t>::TagInfo*>(src);
                src = reinterpret_cast<const char16_t*>(reinterpret_cast<const u8*>(src) +
                                                        tag->length + 8);
            }
            continue;
        }

        dst[dst_index] = c;
        ++dst_index;
        ++src;
    }

    dst[truncated ? dst_size - 1 : dst_index] = 0;
    return !truncated;
}

}  // namespace eui

namespace eui {

// NON_MATCHING: codegen only; escape test order and pointer-difference scaling differ.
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
