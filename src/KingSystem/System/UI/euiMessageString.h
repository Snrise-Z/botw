#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

// Declaration for the (not yet decompiled) eui text string type used by the UI code.

namespace eui {

/// A localized string that can be displayed by a UI widget.
class MessageString {
public:
    MessageString();
    MessageString(s32 index, const char16_t* str);
    MessageString(const sead::SafeStringBase<char16_t>& string);
    MessageString(const MessageString& other);

    MessageString& operator=(const MessageString& other);

    static s32 getMessage(sead::BufferedSafeString* out, const MessageString& msg);

    const char16_t* mString = nullptr;  // 0x00
    s32 mLength = 0;                    // 0x08
};
KSYS_CHECK_SIZE_NX150(MessageString, 0x10);

}  // namespace eui
