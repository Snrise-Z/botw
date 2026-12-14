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
