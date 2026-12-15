#pragma once

#include <basis/seadTypes.h>
#include <prim/seadDelegate.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"
#include "KingSystem/Utils/seadMessageSetBase.h"

// Declaration for the (not yet decompiled) eui text string type used by the UI code.

namespace eui {

class MessageString;

/// A localized string that can be displayed by a UI widget.
class MessageString {
public:
    MessageString();
    MessageString(s32 index, const char16_t* str);
    MessageString(const sead::SafeStringBase<char16_t>& string);
    MessageString(const MessageString& other);

    MessageString& operator=(const MessageString& other);

    static s32 getMessage(sead::BufferedSafeString* out, const MessageString& msg);

    /// Writes a copy of this message with its formatting tags removed to @a out.
    /// The body (0x7100be50d0) has not been decompiled yet; only its signature is known.
    void tryMakeTagStrippedString(sead::BufferedSafeStringBase<char16_t>* out) const;

    const char16_t* mString;  // 0x00
    s32 mLength;              // 0x08
};
KSYS_CHECK_SIZE_NX150(MessageString, 0x10);

/// Processes the application-specific tags of a message string.
void ProcessMessageAppTag(const MessageString& message,
                          sead::IDelegate1<const sead::MessageSet<char16_t>::TagInfo*>* delegate);

}  // namespace eui
